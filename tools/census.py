"""Function census: find every function start the committed function table misses.

The table (config/<cpu>/symbols.txt) is distilled from a Ghidra export, and Ghidra
on this title misses functions: code only reached through a pointer, tiny stubs
between two rows, hand-written runtime helpers, and code past a row's end. This
tool reads the extracted module binaries (read-only) and, per CPU, collects
function starts from

  * bl / blx targets (ARM and Thumb, including Thumb BL pairs)
  * tail-call `b` targets that leave their own function
  * literal-pool words (and words outside any function) that point exactly at
    uncovered code (bit 0 set = Thumb)
  * code sitting in a gap between rows (after a row's true end, padding skipped)

then repeats until no new start turns up, since a new function's own calls can
reveal more. A function's extent is found by a linear flow sweep: it ends at the
first terminator (bx / pop {pc} / ldm {pc} / mov pc / unconditional b) that no
earlier forward branch jumps past, then grows to cover the pool words its own
pc-relative loads reference. It also flags rows that look wrong:

  MIDROW   a call / pointer lands inside an existing row (two functions in one row?)
  LONGER   the row's code really runs past its committed size (internal branch into
           the gap after it), e.g. Ghidra stopping early
  SHORTER  the row's flow ends before its committed size and real code follows
  OVERLAP  committed addr+size runs past the next row's start

    python tools/census.py                 # report to stdout
    python tools/census.py --out FILE      # also write it to FILE
    python tools/census.py --rows          # print NEW rows in symbols_extra.txt format

Nothing is written into config/ by this tool; tools/gen_symbols.py merges
config/<cpu>/symbols_extra.txt (see notes/tooling.md, "Function census").
"""
import argparse
import pathlib
import sys
from collections import defaultdict

REPO = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
import funcs as F  # noqa: E402
import symnames as S  # noqa: E402
from match import MODULES, DSD_EXTRACT  # noqa: E402


def sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


class Mem:
    """All module binaries of one CPU, addressable by RAM address."""

    def __init__(self, cpu):
        self.mods = []
        for name, (rel, base) in MODULES.items():
            if ("arm7" if name == "arm7" else "arm9") != cpu:
                continue
            p = DSD_EXTRACT / rel
            if p.is_file():
                self.mods.append((name, base, p.read_bytes()))

    def module(self, a):
        for name, base, data in self.mods:
            if base <= a < base + len(data):
                return name, base, data
        return None, None, None

    def u16(self, a):
        _, base, d = self.module(a)
        if d is None or a + 2 > base + len(d):
            return None
        return int.from_bytes(d[a - base:a - base + 2], "little")

    def u32(self, a):
        _, base, d = self.module(a)
        if d is None or a + 4 > base + len(d):
            return None
        return int.from_bytes(d[a - base:a - base + 4], "little")


# ---- decoding -------------------------------------------------------------------

def dec_arm(w, pc):
    """(kind, target, target_mode). kinds: bl blx b bcond term addpc pool None."""
    cond = w >> 28
    if cond == 0xF:
        if (w & 0x0E000000) == 0x0A000000:
            t = pc + 8 + (sext(w & 0xFFFFFF, 24) << 2) + ((w >> 23) & 2)
            return "blx", t, "thumb"
        return None, None, None
    if (w & 0x0E000000) == 0x0A000000:
        t = pc + 8 + (sext(w & 0xFFFFFF, 24) << 2)
        if w & 0x01000000:
            return "bl", t, "arm"
        return ("b" if cond == 0xE else "bcond"), t, "arm"
    if (w & 0x0FFFFFF0) == 0x012FFF10:
        return ("term" if cond == 0xE else None), None, None
    if (w & 0x0E108000) == 0x08108000:           # ldm ... {..pc}
        return ("term" if cond == 0xE else None), None, None
    if (w & 0x0F7F0000) == 0x051F0000:           # ldr rX,[pc,#+-imm]
        imm = w & 0xFFF
        pool = pc + 8 + (imm if w & 0x00800000 else -imm)
        if ((w >> 12) & 0xF) == 15 and cond == 0xE:
            return "term", pool, None
        return "pool", pool, None
    if (w & 0x0C10F000) == 0x0410F000:           # ldr pc,[...]
        return ("term" if cond == 0xE else None), None, None
    if (w & 0x0DB0F000) == 0x0120F000:           # msr (Rd field is SBO 1111)
        return None, None, None
    if (w & 0x0C00F000) == 0x0000F000:           # data-processing with Rd = pc
        op = (w >> 21) & 0xF
        if 8 <= op <= 11 or (w & 0x0E000090) == 0x00000090:   # tst/teq/cmp/cmn, mul/ldrh space
            return None, None, None
        if op == 0x4 and ((w >> 16) & 0xF) == 15:  # add pc, pc, rX, lsl #2: jump table
            return "addpc", None, None
        return ("term" if cond == 0xE else None), None, None
    return None, None, None


def dec_thumb(mem, pc):
    """(kind, target, target_mode, length)."""
    h = mem.u16(pc)
    if h is None:
        return None, None, None, 2
    if (h & 0xF800) == 0xF000:
        h2 = mem.u16(pc + 2)
        if h2 is not None and (h2 & 0xF800) in (0xF800, 0xE800):
            off = (sext(h & 0x7FF, 11) << 12) | ((h2 & 0x7FF) << 1)
            t = pc + 4 + off
            if (h2 & 0xF800) == 0xF800:
                return "bl", t, "thumb", 4
            return "blx", t & ~3, "arm", 4
        return None, None, None, 2
    if (h & 0xF800) == 0xE000:
        return "b", pc + 4 + (sext(h & 0x7FF, 11) << 1), "thumb", 2
    if (h & 0xF000) == 0xD000 and ((h >> 8) & 0xF) < 0xE:
        return "bcond", pc + 4 + (sext(h & 0xFF, 8) << 1), "thumb", 2
    if (h & 0xFF87) == 0x4700 or (h & 0xFF00) == 0xBD00 or (h & 0xFF87) == 0x4687:
        return "term", None, None, 2
    if (h & 0xFF87) == 0x4487:
        return "addpc", None, None, 2
    if (h & 0xF800) == 0x4800:
        return "pool", ((pc + 4) & ~3) + (h & 0xFF) * 4, None, 2
    return None, None, None, 2


def sweep(mem, start, mode, limit):
    """Linear flow sweep of one function from `start`, never past `limit`.

    Returns dict(end, code_end, calls=[(t,mode)], branches=[(t,mode,kind)], pools=set()).
    """
    pos, reach, pools = start, start, set()
    calls, branches, entries = [], [], []
    code_end = None
    prev_term = False
    while pos < limit:
        if pos in pools:
            pos += 4
            continue
        if mode == "arm":
            w = mem.u32(pos)
            if w is None:
                break
            kind, t, tm = dec_arm(w, pos)
            ln = 4
            if kind == "addpc":
                # skip the following table of unconditional b's
                q = pos + 8
                while q < limit and (mem.u32(q) or 0) >> 24 == 0xEA:
                    branches.append((dec_arm(mem.u32(q), q)[1], "arm", "bcond"))
                    q += 4
                reach = max(reach, q)
        else:
            kind, t, tm, ln = dec_thumb(mem, pos)
            if kind == "addpc":
                # mwccarm Thumb switch: halfword offset table right after add pc;
                # entries are small even offsets. Cover them.
                q = pos + 2
                q = (q + 3) & ~3 if (mem.u16(q) == 0) else q
                while q < limit:
                    e = mem.u16(q)
                    if e is None or e & 1 or e >= 0x1000:
                        break
                    q += 2
                reach = max(reach, q)
        if prev_term and pos > start and (
                (mode == "arm" and (mem.u32(pos) or 0) & 0xFFFF4000 == 0xE92D4000) or
                (mode == "thumb" and (mem.u16(pos) or 0) & 0xFF00 == 0xB500)):
            entries.append(pos)          # push {..lr} right after a terminator: new entry
        prev_term = kind in ("term", "b")
        if kind in ("bl", "blx"):
            calls.append((t, tm))
        elif kind in ("b", "bcond"):
            branches.append((t, tm, kind))
            if start <= t < limit and t > pos:
                reach = max(reach, t)
        elif kind == "pool" or (kind == "term" and t is not None):
            if t is not None and t >= pos and t < limit:
                pools.add(t)
        if (kind == "term" or kind == "b") and reach <= pos:
            code_end = pos + ln
            break
        pos += ln
    terminated = code_end is not None
    if code_end is None:
        code_end = min(pos, limit)
    end = code_end
    for p in pools:
        if p >= end and p + 4 <= limit:
            end = p + 4
    return {"end": end, "code_end": code_end, "terminated": terminated, "calls": calls, "entries": entries,
            "branches": branches, "pools": pools}


def plausible(mem, a, mode, strong=False):
    if mode == "arm":
        if a & 3:
            return False
        ws = [mem.u32(a + i * 4) for i in range(3)]
        if None in ws or ws[0] == 0 or ws[0] >> 28 != 0xE:
            return False
        if any(w >> 28 == 0xF and (w & 0x0E000000) != 0x0A000000 for w in ws):
            return False
        if strong:
            return (ws[0] & 0xFFFF0000) == 0xE92D0000 or ws[0] == 0xE52DE004 \
                or all(w >> 28 == 0xE for w in ws)
        return True
    if a & 1:
        return False
    h = mem.u16(a)
    if h in (None, 0, 0xFFFF) or (h & 0xF800) in (0xF800, 0xE800) or (h & 0xFF00) == 0xDE00:
        return False
    if strong:
        return (h & 0xFE00) == 0xB400 or h == 0x4770 or (h & 0xFF00) == 0xB500
    return True


def veneer_at(mem, a, cpu):
    """(size, target, target_mode) when `a` holds a linker veneer, else None.

    mwldarm emits these for interworking / far branches; they have no source, so
    they are reported but never added as functions:
      Thumb `bx pc; nop` + ARM `ldr pc,[pc,#-4]; .word T`        (12 bytes)
      Thumb `bx pc; nop` + ARM `ldr ip,[pc]; bx ip; .word T`     (16 bytes)
      ARM `ldr pc,[pc,#-4]; .word T` (8) / `ldr ip,[pc]; bx ip; .word T` (12)
    """
    def arm_part(b):
        w = mem.u32(b)
        if w == 0xE51FF004:
            t = mem.u32(b + 4) or 0
            # ldr pc interworks on ARMv5 (arm9) only
            return 8, t & ~1, ("thumb" if (t & 1 and cpu == "arm9") else "arm")
        if w == 0xE59FC000 and mem.u32(b + 4) == 0xE12FFF1C:
            t = mem.u32(b + 8) or 0
            return 12, t & ~1, ("thumb" if t & 1 else "arm")
        return None
    if a & 3 == 0:
        r = arm_part(a)
        if r:
            return r
    if mem.u16(a) == 0x4778 and mem.u16(a + 2) == 0x46C0 and (a + 4) & 3 == 0:
        r = arm_part(a + 4)
        if r:
            return r[0] + 4, r[1], r[2]
    return None


def thumb_valid(mem, a, end):
    """No undefined / unpaired halfwords in [a, end) (ARMv4T/v5 Thumb)."""
    p = a
    while p < end:
        h = mem.u16(p)
        if h is None or (h & 0xFF00) in (0xDE00, 0xBE00, 0xBF00) or 0xB100 <= h < 0xB400                 or 0xB600 <= h < 0xBC00 or (h & 0xF800) in (0xF800, 0xE800):
            return False
        if (h & 0xF800) == 0xF000:
            h2 = mem.u16(p + 2)
            if h2 is None or (h2 & 0xF800) not in (0xF800, 0xE800):
                return False
            p += 4
            continue
        p += 2
    return True


def gap_function(mem, g, lim, cpu):
    """(mode, end) when unreferenced gap code at g decodes as a clean function, else None.

    Accepted: a sweep that ends in a terminator before `lim`, over instructions that
    all decode (Thumb), or whose words are >= 75% unconditional (ARM)."""
    for mode in (("arm", "thumb") if g & 3 == 0 else ("thumb",)):
        if not plausible(mem, g, mode):
            continue
        s = sweep(mem, g, mode, lim)
        ce = s["code_end"]
        if not s["terminated"] or ce <= g:
            continue
        p = ce - (4 if mode == "arm" else 2)
        if mode == "arm":
            last = mem.u32(p)
            if dec_arm(last, p)[0] not in ("term", "b"):
                continue
            ws = [mem.u32(q) for q in range(g, ce, 4) if q not in s["pools"]]
            if sum(1 for w in ws if w >> 28 == 0xE) * 3 < len(ws):
                continue
            if any(w >> 28 == 0xF and (w & 0x0E000000) != 0x0A000000 for w in ws):
                continue
        else:
            if dec_thumb(mem, p)[0] not in ("term", "b") and                     dec_thumb(mem, ce - 4)[0] not in ("term", "b"):
                continue
            if not thumb_valid(mem, g, ce):
                continue
            # ARM code read as Thumb: every upper halfword is 0xExxx
            hi = [mem.u16(q + 2) for q in range(g & ~3, ce - 2, 4)]
            if hi and sum(1 for h in hi if h >> 12 == 0xE) * 3 > len(hi):
                continue
        return mode, s["end"]
    return None


def guess_mode(mem, a):
    if a & 3 == 0 and plausible(mem, a, "arm") and (mem.u32(a + 4) or 0) >> 28 == 0xE:
        return "arm"
    return "thumb"


def padding_end(mem, a, limit):
    """Skip zero halfwords (alignment padding) from a."""
    while a < limit and mem.u16(a) in (0, 0x46C0):
        a += 2
    return a


# ---- census ---------------------------------------------------------------------

def committed_rows(cpu):
    _, rows = S.read_symbols(cpu)
    modes = {(f["cpu"], f["addr"]): f["mode"] for f in F.load_funcs()}
    for r in rows:
        r["mode"] = modes.get((cpu, r["addr"]))
    return rows


def census(cpu):
    mem = Mem(cpu)
    rows = committed_rows(cpu)
    rows = [r for r in rows if r["module"] in {m[0] for m in mem.mods}]
    for r in rows:
        if r["mode"] is None:
            r["mode"] = guess_mode(mem, r["addr"])
    funcs = {r["addr"]: {"mode": r["mode"], "row": r, "ev": set()} for r in rows}
    mod_end = {}
    for name, base, data in mem.mods:
        ends = [r["addr"] + r["size"] for r in rows if r["module"] == name]
        mod_end[name] = (min([r["addr"] for r in rows if r["module"] == name] or [base]),
                         max(ends or [base]), base + len(data))
    report = {"midrow": defaultdict(set), "longer": [], "shorter": [], "overlap": [],
              "doubt": {}}

    def limit_of(a, starts):
        name, base, data = mem.module(a)
        i = _bisect(starts, a)
        nxt = starts[i + 1] if i + 1 < len(starts) else base + len(data)
        return min(nxt, base + len(data))

    for _ in range(60):
        starts = sorted(funcs)
        info = {}
        for a in starts:
            v = funcs[a].get("veneer")
            if v:
                info[a] = {"end": a + v[0], "calls": [(v[1], v[2])] if mem.module(v[1])[0] else [],
                           "entries": [],
                           "branches": [], "pools": set()}
                continue
            info[a] = sweep(mem, a, funcs[a]["mode"], limit_of(a, starts))
        # covered extent per function: max(flow end, committed size), bounded
        cover = {}
        for a in starts:
            lim = limit_of(a, starts)
            row = funcs[a]["row"]
            e = info[a]["end"]
            if row:
                e = max(e, min(a + row["size"], lim))
            cover[a] = e
        cand = defaultdict(set)   # addr -> {(evidence, mode)}
        for a in starts:
            s = info[a]
            for t, tm in s["calls"]:
                cand[t].add(("bl", tm, a))
            for t, tm, kind in s["branches"]:
                if kind == "b" and not (a <= t < cover[a]):
                    cand[t].add(("tail", tm, a))
            for e in s["entries"]:
                if funcs[a]["row"] is None:
                    cand[e].add(("entry", funcs[a]["mode"], a))
                else:
                    report["midrow"][(a, e)].add(("entry", a))
            for p in s["pools"]:
                v = mem.u32(p)
                if v is not None and mem.module(v & ~1)[0]:
                    cand[v & ~1].add(("ptr", "thumb" if v & 1 else "arm", a))
        # words outside every function extent (data, gaps) that point into code
        for name, base, data in mem.mods:
            a = (base + 3) & ~3
            j = 0
            while a + 4 <= base + len(data):
                while j < len(starts) and cover[starts[j]] <= a:
                    j += 1
                if j < len(starts) and starts[j] <= a < cover[starts[j]]:
                    a = (cover[starts[j]] + 3) & ~3
                    continue
                v = mem.u32(a)
                if v and mem.module(v & ~1)[0]:
                    cand[v & ~1].add(("data", "thumb" if v & 1 else "arm", a))
                a += 4
        new = {}

        def owner(t):
            i = _bisect(starts, t)
            if i >= 0 and starts[i] <= t < cover[starts[i]]:
                return starts[i]
            return None

        for t, evs in cand.items():
            if t in funcs:
                continue
            o = owner(t)
            kinds = {e[0] for e in evs}
            if o is not None and funcs[o]["row"] is None and "entry" in kinds:
                o = None
            if o is not None and funcs[o]["row"] is None and t >= info[o]["code_end"]                     and kinds & {"bl", "tail"} and len({e[1] for e in evs}) == 1                     and plausible(mem, t, next(iter(evs))[1]):
                # lands after the owner's code, in its pool extension: hand-written asm
                # whose .ltorg sits after a later function. A start of its own.
                o = None
            if o is not None:
                if kinds & {"bl", "tail", "ptr"}:
                    report["midrow"][(o, t)] |= {(e[0], e[2]) for e in evs}
                continue
            name = mem.module(t)[0]
            if name is None:
                continue
            v = veneer_at(mem, t, cpu)
            if v:
                new[t] = {"mode": "veneer", "row": None, "veneer": v,
                          "ev": {(e[0], e[2]) for e in evs}}
                continue
            lo, hi, mend = mod_end[name]
            mode = sorted({e[1] for e in evs})[0] if len({e[1] for e in evs}) == 1 else None
            if mode is None:
                report["doubt"][t] = f"conflicting modes {sorted(evs)}"
                continue
            if kinds <= {"data"} and not (lo <= t < hi):
                continue                      # pointer into data, not code
            if kinds <= {"data"} and not plausible(mem, t, mode, strong=True):
                report["doubt"][t] = "only a data word points here; start not function-like"
                continue
            if not plausible(mem, t, mode):
                if kinds & {"bl", "tail"}:
                    report["doubt"][t] = f"{'/'.join(sorted(kinds))} target does not decode as {mode}"
                continue
            new[t] = {"mode": mode, "row": None, "ev": {(e[0], e[2]) for e in evs}}
        # gap code
        for a in starts:
            lim = limit_of(a, starts)
            g = padding_end(mem, (cover[a] + 1) & ~1, lim)
            if g >= lim or g in new:
                continue
            if any(g < n < lim for n in new):
                lim = min(n for n in new if g < n < lim)
            name = mem.module(g)[0]
            src = a
            while g < lim and g < mod_end[name][1]:
                v = veneer_at(mem, g, cpu)
                if v:
                    new[g] = {"mode": "veneer", "row": None, "veneer": v, "ev": {("gap", src)}}
                    src, g = g, padding_end(mem, g + v[0], lim)
                    continue
                gf = gap_function(mem, g, lim, cpu)
                if not gf and src == a:
                    # a stray pool word the previous function's sweep did not claim:
                    # retry a few bytes on, but only at a push/stmdb start
                    for k in range(2, 0x12, 2):
                        h = g + k
                        if h >= lim:
                            break
                        if (plausible(mem, h, "thumb", strong=True) or
                                plausible(mem, h, "arm", strong=True)) and                                 ((mem.u16(h) or 0) & 0xFF00 == 0xB500 or
                                 (mem.u32(h) or 0) & 0xFFFF4000 == 0xE92D4000):
                            gf = gap_function(mem, h, lim, cpu)
                            if gf:
                                report["doubt"].setdefault(
                                    g, f"0x{h - g:x} unclaimed bytes 0x{g:08x}-0x{h:08x} (stray pool?) "
                                       f"before gap function 0x{h:08x}")
                                g = h
                                break
                if not gf:
                    break
                new[g] = {"mode": gf[0], "row": None, "ev": {("gap", src)}}
                src, g = g, padding_end(mem, (gf[1] + 1) & ~1, lim)
            if g >= lim or src != a:
                continue
            if g < mod_end[name][1]:
                report["doubt"].setdefault(g, f"gap bytes 0x{g:08x}-0x{lim:08x} after {fname(funcs[a], a)} not function-like")
        if not new:
            break
        funcs.update(new)
        for t in new:
            report["doubt"].pop(t, None)

    # final pass: sizes and row checks
    starts = sorted(funcs)
    out_new = []
    for a in starts:
        lim = limit_of(a, starts)
        f = funcs[a]
        if f.get("veneer"):
            continue
        s = sweep(mem, a, f["mode"], lim)
        row = f["row"]
        if row is None:
            out_new.append((a, f["mode"], s["end"] - a, f["ev"], mem.module(a)[0], lim))
            continue
        tsz = F.true_size({"size": row["size"], "mode": f["mode"],
                           "bytes": _bytes(mem, a, row["size"]).hex()})
        if a + row["size"] > lim:
            report["overlap"].append((row, lim))
        if s["end"] > a + tsz:
            # only a real extension if an internal branch reaches past the committed end
            if any(a + tsz <= t < s["end"] for t, _, _ in s["branches"]):
                report["longer"].append((row, s["end"] - a, tsz))
        elif s["end"] < a + row["size"]:
            g = padding_end(mem, (s["end"] + 1) & ~1, a + row["size"])
            if g < a + row["size"]:
                report["shorter"].append((row, s["end"] - a, g))
    for t in list(report["doubt"]):
        if t in funcs:
            del report["doubt"][t]
    return mem, funcs, out_new, report


def _bisect(xs, a):
    lo, hi = 0, len(xs)
    while lo < hi:
        m = (lo + hi) // 2
        if xs[m] <= a:
            lo = m + 1
        else:
            hi = m
    return lo - 1


def _bytes(mem, a, n):
    _, base, d = mem.module(a)
    return d[a - base:a - base + n]


def fname(f, a):
    return f["row"]["name"] if f.get("row") else f"FUN_{a:08x}"


BUCKETS = [("arm9", None, 0x0232C8C0, "arm9 <0x0232c8c0"),
           ("arm9", 0x0232C8C0, 0x02335ABC, "arm9 0x0232c8c0-0x02335abc"),
           ("arm9", 0x02335ABC, None, "arm9 >=0x02335abc"),
           ("arm7", None, 0x022D1F0C, "arm7 <0x022d1f0c"),
           ("arm7", 0x022D1F0C, None, "arm7 >=0x022d1f0c")]


def bucket(cpu, a):
    for c, lo, hi, label in BUCKETS:
        if c == cpu and (lo is None or a >= lo) and (hi is None or a < hi):
            return label
    return "?"


# LONGER rows NOT resized: hand-written runtime / crt0 assembly whose shared tails make
# a flow sweep run into a neighbour's body. Left at the export's size.
RESIZE_SKIP = {
    ("arm9", 0x02000DFC): "do_autoload (crt0 asm)",
    ("arm7", 0x022C00C0): "do_autoload (crt0 asm)",
    ("arm9", 0x02335E0C): "_s32_div_f (MSL asm, shared tail)",
    ("arm7", 0x022C4014): "_s32_div_f (MSL asm, shared tail)",
}
# Hand-checked rows the sweep cannot decide on its own (cpu, module, addr, size, mode, why).
MANUAL = [
    ("arm7", "arm7", 0x022CE8B0, 0x1194, "arm",
     "export-size-wrong: code runs to bx lr at 0x022cfa34 + 3 pool words; export says 0x114c"),
    ("arm7", "arm7", 0x022C3F88, 0x3C, "arm",
     "second-entry: push after _ll_udiv's b, same shape as arm9 _ull_mod 0x02335db0"),
]
EXTRA_HEADER = [
    "# Functions the Ghidra export (extracted/pictochat_funcs.json) misses, or sizes it gets",
    "# wrong, found by tools/census.py and checked against the ROM. Merge rule (tools/funcs.py",
    "# load_funcs): a row whose addr is in the export overrides its size+mode; any other row",
    "# is added. tools/gen_symbols.py then writes them into symbols.txt like any other row.",
    "# Sizes here INCLUDE the function's own literal pool. Refresh: python tools/census.py --extra",
]


def write_extra(cpu, new, rep):
    path = REPO / "config" / cpu / "symbols_extra.txt"
    rows = {}
    for x in F.load_extra(cpu):
        line = next(l for l in path.read_text(encoding="utf-8").splitlines()
                    if l.startswith(f"name={x['name']} ") and f"addr=0x{x['addr']:08x}" in l)
        rows[x["addr"]] = line
    def add(name, mod, a, size, mode, why):
        rows.setdefault(a, f"name={name} module={mod} addr=0x{a:08x} size=0x{size:x} "
                           f"mode={mode} why={why}")
    for a, mode, size, ev, mod, lim in new:
        kinds = "+".join(sorted({k for k, _ in ev}))
        add(f"FUN_{a:08x}", mod, a, size, mode, f"new-{kinds}")
    for row, flow, tsz in rep["longer"]:
        if (cpu, row["addr"]) in RESIZE_SKIP:
            continue
        add(row["name"], row["module"], row["addr"], flow, row["mode"],
            f"export-size-short: internal branch past 0x{row['size']:x}")
    for c, mod, a, size, mode, why in MANUAL:
        if c == cpu:
            add(f"FUN_{a:08x}", mod, a, size, mode, why)
    path.write_text("\n".join(EXTRA_HEADER + [rows[a] for a in sorted(rows)]) + "\n",
                    encoding="utf-8")
    return len(rows)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out")
    ap.add_argument("--rows", action="store_true",
                    help="print NEW functions as symbols_extra.txt rows")
    ap.add_argument("--cpu", choices=("arm9", "arm7"))
    ap.add_argument("--extra", action="store_true",
                    help="merge NEW starts, short-row resizes and MANUAL rows into "
                         "config/<cpu>/symbols_extra.txt (existing rows kept)")
    args = ap.parse_args()
    lines = []
    rows_out = []
    for cpu in ("arm9", "arm7"):
        if args.cpu and cpu != args.cpu:
            continue
        mem, funcs, new, rep = census(cpu)
        if args.extra:
            n = write_extra(cpu, new, rep)
            print(f"wrote config/{cpu}/symbols_extra.txt ({n} rows)", file=sys.stderr)
        lines.append(f"== {cpu}: {sum(1 for f in funcs.values() if f['row'])} committed rows, "
                     f"{len(new)} new starts")
        for a, mode, size, ev, mod, lim in new:
            evs = ",".join(sorted(f"{k}@{x:08x}" for k, x in ev)[:4])
            more = "" if len(ev) <= 4 else f",+{len(ev) - 4}"
            trail = lim - (a + size)
            lines.append(f"NEW     {mod:15s} 0x{a:08x} {mode:5s} size=0x{size:x} "
                         f"(next 0x{lim:08x}, +0x{trail:x} after) [{bucket(cpu, a)}] {evs}{more}")
            rows_out.append(f"name=FUN_{a:08x} module={mod} addr=0x{a:08x} size=0x{size:x} mode={mode}")
        for a in sorted(a for a, f in funcs.items() if f.get("veneer")):
            sz, t, tm = funcs[a]["veneer"]
            lines.append(f"VENEER  0x{a:08x} size=0x{sz:x} -> 0x{t:08x} {tm} (linker veneer, not a function)")
        for (o, t), evs in sorted(rep["midrow"].items()):
            evs_s = ",".join(sorted(f"{k}@{x:08x}" for k, x in evs)[:4])
            lines.append(f"MIDROW  {fname(funcs[o], o)} +0x{t - o:x} = 0x{t:08x} {evs_s}")
        for row, flow, tsz in rep["longer"]:
            skip = RESIZE_SKIP.get((cpu, row["addr"]))
            lines.append(f"LONGER  {row['name']} 0x{row['addr']:08x} committed=0x{row['size']:x} "
                         f"(true 0x{tsz:x}) flow=0x{flow:x}"
                         + (f"  [left: {skip}]" if skip else ""))
        for row, flow, g in rep["shorter"]:
            lines.append(f"SHORTER {row['name']} 0x{row['addr']:08x} committed=0x{row['size']:x} "
                         f"flow=0x{flow:x} next code at 0x{g:08x}")
        for row, lim in rep["overlap"]:
            lines.append(f"OVERLAP {row['name']} 0x{row['addr']:08x}+0x{row['size']:x} runs past 0x{lim:08x}")
        for t, why in sorted(rep["doubt"].items()):
            lines.append(f"DOUBT   0x{t:08x} {why}")
    text = "\n".join(lines) + "\n"
    sys.stdout.write("\n".join(rows_out) + "\n" if args.rows else text)
    if args.out:
        pathlib.Path(args.out).write_text(text, encoding="utf-8")


if __name__ == "__main__":
    main()
