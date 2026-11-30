"""Check relocation TARGETS of matched functions against the ROM.

match.py / verify_batch.py / pr_linkcheck.py compare bytes with every relocation
slot wildcarded, so a function that calls the wrong callee or loads the wrong
global still "matches" (rulebook 10.1.x). This tool closes that gap: it compiles
each src file the same way pr_linkcheck does (same flags logic, every
pinned build), finds the object symbol that byte-matches each function the file
defines (looked up by name in config/<cpu>/symbols.txt, tools/symnames.py),
and for every relocation in that function resolves the referenced symbol to an
address and compares it with what the ROM actually holds at that slot:

  ARM b/bl/blx (24-bit), Thumb bl/blx pairs and b, absolute pool words
  (R_ARM_ABS32 with addend, Thumb bit tolerated), R_ARM_REL32.

Symbol name -> address, in this order:
  1. a function in the same object that matched one of the file's functions
  2. functions defined in src/ (same CPU), at their symbols.txt rows
  3. config/<cpu>/symbols.txt names
  4. link names learnt from earlier runs (build/reloc_linkmap.json: the object
     symbol each function compiled to, e.g. a CW-mangled C++ name)
  5. an 8-hex address suffix (FUN_/G_/D_/data_/unk_/func_ ..._xxxxxxxx)
  6. a C++ name whose Class::Method matches exactly one src function (CW vs Itanium)
Local data (string literals, statics) is checked by content: the ROM bytes at the
pool word's address must equal the object's data bytes. Anything else is
UNRESOLVED and reported, never silently passed. A placeholder that resolves by its
address although that address now has a real name is flagged STALE NAME (right
target, but a link by name would fail: rulebook 10.1.20); it does not change the
verdict.

Verdict per function: TARGETS-OK, WRONG-TARGET, UNRESOLVED (some slot could not be
checked, none wrong), or NOMATCH (no symbol byte-matched; targets not checked).

Usage:
  python tools/reloccheck.py --files src/arm9/a.c src/arm7/b.cpp
  python tools/reloccheck.py --base 4336494      # src files changed since a commit
  python tools/reloccheck.py --all               # every file in src/
  options: -v (print every slot), --json out.json, --fail (exit 1 on WRONG-TARGET)
"""
import argparse
import io
import json
import pathlib
import re
import struct
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
import match as M  # noqa: E402
import symnames as S  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402

SYM_LINE_RE = re.compile(
    r"^name=(\S+)\s+module=(\S+)\s+addr=0x([0-9a-fA-F]+)\s+size=0x([0-9a-fA-F]+)")
ADDR_SUFFIX_RE = re.compile(r"_([0-9a-fA-F]{8})$")
LINKMAP = REPO / "build" / "reloc_linkmap.json"

R_ARM_PC24, R_ARM_ABS32, R_ARM_REL32 = 1, 2, 3
R_ARM_THM_CALL = 10
R_ARM_PLT32, R_ARM_CALL, R_ARM_JUMP24, R_ARM_THM_JUMP24 = 27, 28, 29, 30
R_ARM_THM_JUMP11, R_ARM_THM_JUMP8 = 102, 103
ARM_BRANCH = {R_ARM_PC24, R_ARM_PLT32, R_ARM_CALL, R_ARM_JUMP24}
THUMB_BRANCH = {R_ARM_THM_CALL, R_ARM_THM_JUMP24, R_ARM_THM_JUMP11, R_ARM_THM_JUMP8}


def cpu_of(module):
    return "arm7" if module == "arm7" else "arm9"


def markers(path, text=None, cpu=None):
    """[(module, addr, name)] for every function a source file defines that has a
    row in its CPU's symbols.txt (tools/symnames.py file_functions), in file order.
    `cpu` overrides the path rule (src/arm7/ -> arm7, else arm9) for a scratch copy."""
    return [(module, addr, name) for name, module, addr, _ in S.file_functions(path, text, cpu)]


# ---------------------------------------------------------------- ROM access
_ROM = {}


def rom_module(module):
    if module not in _ROM:
        rel, base = M.MODULES[module]
        _ROM[module] = (base, (M.DSD_EXTRACT / rel).read_bytes())
    return _ROM[module]


def rom_read(cpu, addr, n):
    """Bytes at a RAM address on the given CPU, or None if no module covers it."""
    for module in M.MODULES:
        if cpu_of(module) != cpu:
            continue
        base, data = rom_module(module)
        if base <= addr and addr + n <= base + len(data):
            return data[addr - base:addr - base + n]
    return None


# ---------------------------------------------------------------- name keys
def _cw_key(name):
    """'Method__5ClassFv' -> 'Class::Method', 'Func__Fi' -> 'Func' (CodeWarrior mangling)."""
    m = re.match(r"^(__\w+?|\w+?)__(\w*)$", name)
    if not m:
        return None
    meth, rest = m.groups()
    parts = []
    if rest.startswith("Q") and len(rest) > 1 and rest[1].isdigit():
        n, i = int(rest[1]), 2
        for _ in range(n):
            j = i
            while j < len(rest) and rest[j].isdigit():
                j += 1
            if j == i:
                return None
            ln = int(rest[i:j])
            parts.append(rest[j:j + ln])
            i = j + ln
    elif rest[:1].isdigit():
        j = 0
        while rest[j].isdigit():
            j += 1
        parts.append(rest[j:j + int(rest[:j])])
    elif not rest.startswith("F"):
        return None
    if parts:
        meth = {"__ct": parts[-1], "__dt": "~" + parts[-1]}.get(meth, meth)
    return "::".join(parts + [meth])


def _itanium_key(name):
    if not name.startswith("_Z"):
        return None
    try:
        import demangle as D
        d = D.demangle(name)
    except Exception:
        return None
    return d["qualified"] if d else None


def name_key(name):
    return _itanium_key(name) or _cw_key(name)


# ---------------------------------------------------------------- name index
class Index:
    """name -> {addr} per CPU, from src definitions, symbols.txt and the link map."""

    def __init__(self):
        self.marker = {"arm9": {}, "arm7": {}}
        self.symtxt = {"arm9": {}, "arm7": {}}
        self.link = {"arm9": {}, "arm7": {}}
        self.key = {"arm9": {}, "arm7": {}}
        self.marker_at = {}  # (module, addr) -> name
        self.real_at = {"arm9": {}, "arm7": {}}  # addr -> non-placeholder names
        for p in S.src_files():
            for module, addr, name in markers(p):
                cpu = cpu_of(module)
                self.marker[cpu].setdefault(name, set()).add(addr)
                self.marker_at[(module, addr)] = name
                k = name_key(name)
                if k:
                    self.key[cpu].setdefault(k, set()).add(addr)
        for cpu in ("arm9", "arm7"):
            sf = REPO / "config" / cpu / "symbols.txt"
            if sf.is_file():
                for line in sf.read_text(encoding="utf-8").splitlines():
                    m = SYM_LINE_RE.match(line.strip())
                    if m:
                        self.symtxt[cpu].setdefault(m.group(1), set()).add(int(m.group(3), 16))
        import symnames
        for cpu in ("arm9", "arm7"):
            for table in (self.marker[cpu], self.symtxt[cpu]):
                for n, addrs in table.items():
                    if not symnames.is_placeholder(n):
                        for a in addrs:
                            self.real_at[cpu].setdefault(a, set()).add(n)
        if LINKMAP.is_file():
            try:
                for cpu, d in json.loads(LINKMAP.read_text()).items():
                    for n, a in d.items():
                        self.link[cpu].setdefault(n, set()).update(a)
            except (ValueError, KeyError):
                pass

    def learn(self, cpu, link_name, addr):
        self.link[cpu].setdefault(link_name, set()).add(addr)

    def save_linkmap(self):
        LINKMAP.parent.mkdir(exist_ok=True)
        LINKMAP.write_text(json.dumps(
            {c: {n: sorted(a) for n, a in d.items()} for c, d in self.link.items()},
            indent=0, sort_keys=True))

    def resolve(self, cpu, name):
        """({addr, ...}, how) or (None, why)."""
        for table, how in ((self.marker, "src"), (self.symtxt, "symbols.txt"),
                           (self.link, "linkmap")):
            if name in table[cpu]:
                return table[cpu][name], how
        m = ADDR_SUFFIX_RE.search(name)
        if m:
            return {int(m.group(1), 16)}, "addr-suffix"
        k = name_key(name)
        if k and len(self.key[cpu].get(k, ())) == 1:
            return self.key[cpu][k], f"key {k}"
        return None, "name not defined in src, not in symbols.txt or linkmap and carries no address"


# ---------------------------------------------------------------- object access
def obj_functions(elf):
    """[(name, section_index, value, size)] for every real function symbol."""
    st = elf.get_section_by_name(".symtab")
    if st is None:
        return []
    return [(s.name, s["st_shndx"], s["st_value"] & ~1, s["st_size"]) for s in st.iter_symbols()
            if s["st_info"]["type"] == "STT_FUNC" and s.name and not s.name.startswith("$")
            and s["st_size"] > 0 and isinstance(s["st_shndx"], int)]


def func_relocs(elf, shndx, start, size):
    """Relocations inside [start, start+size) of section shndx, with symbol detail.
    Uses the relocation section whose sh_info names this section (mwccarm emits one
    .text per function, all named '.text', so lookup by name finds the wrong one)."""
    out = []
    data = elf.get_section(shndx).data()
    for sec in elf.iter_sections():
        if sec["sh_type"] not in ("SHT_REL", "SHT_RELA") or sec["sh_info"] != shndx:
            continue
        symtab = elf.get_section(sec["sh_link"])
        for r in sec.iter_relocations():
            o = r["r_offset"] - start
            if not 0 <= o < size:
                continue
            s = symtab.get_symbol(r["r_info_sym"])
            rtype = r["r_info_type"]
            if sec["sh_type"] == "SHT_RELA":
                addend = r["r_addend"]
            elif rtype in (R_ARM_ABS32, R_ARM_REL32):
                addend = struct.unpack_from("<i", data, r["r_offset"])[0]
            else:
                addend = None
            out.append({"off": o, "type": rtype, "sym": s.name, "stype": s["st_info"]["type"],
                        "shndx": s["st_shndx"], "svalue": s["st_value"], "ssize": s["st_size"],
                        "addend": addend})
    return out


def wildcard(relocs):
    """Exact byte offsets the relocations occupy (not whole words: see
    match.RelocSet for the false matches word wildcards let through)."""
    w = set()
    for r in relocs:
        w.update(range(r["off"], r["off"] + (2 if r["type"] in (R_ARM_THM_JUMP11, R_ARM_THM_JUMP8) else 4)))
    return w


def bytes_match(code, tgt, wild):
    return len(code) == len(tgt) and all(i in wild or code[i] == tgt[i] for i in range(len(code)))


# ---------------------------------------------------------------- ROM slot decoding
def _sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def decode_slot(cpu, func_addr, off, rtype):
    """(found_addr, kind) the ROM holds at this slot, or (None, why)."""
    p = func_addr + off
    raw = rom_read(cpu, p, 4)
    if raw is None:
        return None, f"slot 0x{p:08x} outside every {cpu} module"
    if rtype == R_ARM_ABS32:
        return struct.unpack("<I", raw)[0], "word"
    if rtype == R_ARM_REL32:
        return (struct.unpack("<I", raw)[0] + p) & 0xFFFFFFFF, "rel32"
    if rtype in ARM_BRANCH:
        w = struct.unpack("<I", raw)[0]
        if (w & 0x0E000000) != 0x0A000000:
            return None, f"ROM word {w:08x} is not an ARM branch"
        t = p + 8 + (_sext(w & 0xFFFFFF, 24) << 2)
        if (w >> 28) == 0xF:
            t += ((w >> 24) & 1) << 1
            return t, "arm-blx"
        return t, "arm-bl" if w & 0x01000000 else "arm-b"
    if rtype in THUMB_BRANCH:
        h1, h2 = struct.unpack("<HH", raw)
        if (h1 & 0xF800) == 0xF000 and (h2 & 0xE800) == 0xE800:
            offv = _sext(((h1 & 0x7FF) << 12) | ((h2 & 0x7FF) << 1), 23)
            if h2 & 0x1000:
                return p + 4 + offv, "thumb-bl"
            return ((p + 4) & ~3) + offv, "thumb-blx"
        if (h1 & 0xF800) == 0xE000:
            return p + 4 + _sext((h1 & 0x7FF) << 1, 12), "thumb-b"
        if (h1 & 0xF000) == 0xD000:
            return p + 4 + _sext((h1 & 0xFF) << 1, 9), "thumb-bcc"
        return None, f"ROM halfwords {h1:04x} {h2:04x} are not a Thumb branch"
    return None, f"relocation type {rtype} not decoded"


# ---------------------------------------------------------------- per-function check
def check_function(elf, fsym, module, addr, index, local_addr=None):
    """Check every relocation of object function `fsym` (a obj_functions() tuple)
    placed at ROM `addr`. local_addr: {obj function name: ROM addr} for functions of
    the same object already matched to the file's functions. Returns {verdict, slots}."""
    cpu = cpu_of(module)
    local_addr = local_addr or {}
    name, shndx, start, size = fsym
    funcs = obj_functions(elf)
    slots = []
    for r in func_relocs(elf, shndx, start, size):
        rtype = r["type"]
        found, kind = decode_slot(cpu, addr, r["off"], rtype)
        slot = {"off": r["off"], "sym": r["sym"] or "<section>", "type": rtype}
        slots.append(slot)
        if found is None:
            slot.update(verdict="UNRESOLVED", why=kind)
            continue
        slot["got"] = found
        A = r["addend"] or 0
        if rtype in ARM_BRANCH:
            A += 8
        elif rtype in THUMB_BRANCH:
            A += 4
        if r["stype"] == "STT_SECTION" or (r["shndx"] != "SHN_UNDEF" and isinstance(r["shndx"], int)):
            # defined in this object
            sec = elf.get_section(r["shndx"])
            soff = (r["svalue"] if r["stype"] != "STT_SECTION" else 0) + A
            if sec["sh_flags"] & 0x4:  # SHF_EXECINSTR: a local function
                owner = next((f for f in funcs if f[1] == r["shndx"] and f[2] <= soff < f[2] + max(f[3], 1)), None)
                if owner is None:
                    slot.update(verdict="UNRESOLVED", why=f"local code at {sec.name}+0x{soff:x} has no function symbol")
                    continue
                base = local_addr.get(owner[0])
                how = "same-object"
                if base is None:
                    s, how = index.resolve(cpu, owner[0])
                    if s is None or len(s) != 1:
                        slot.update(verdict="UNRESOLVED", sym=owner[0],
                                    why=f"local function '{owner[0]}' not matched to a function of this file")
                        continue
                    base = next(iter(s))
                want = base + (soff - owner[2])
                slot.update(sym=owner[0], want=want, how=how)
                ok = found in (want, want | 1, want & ~1) if rtype in (R_ARM_ABS32, R_ARM_REL32) \
                    else (found & ~1) == (want & ~1) or (kind == "thumb-blx" and found == want & ~3)
                slot["verdict"] = "OK" if ok else "WRONG-TARGET"
                continue
            # local data: compare content at the ROM address the slot points to
            if rtype not in (R_ARM_ABS32, R_ARM_REL32):
                slot.update(verdict="UNRESOLVED", why=f"branch into data section {sec.name}")
                continue
            if sec["sh_type"] == "SHT_NOBITS":
                slot.update(verdict="UNRESOLVED", why=f"local {sec.name} object (no content to compare)")
                continue
            data = sec.data()
            n = min(32, len(data) - soff)
            rom = rom_read(cpu, found, n) if n > 0 else None
            if rom is None:
                slot.update(verdict="UNRESOLVED", why=f"local {sec.name}+0x{soff:x}: ROM 0x{found:08x} unreadable")
                continue
            dwild = set()
            for rs in elf.iter_sections():
                if rs["sh_type"] in ("SHT_REL", "SHT_RELA") and rs["sh_info"] == r["shndx"]:
                    for rr in rs.iter_relocations():
                        o = rr["r_offset"] - soff
                        dwild.update(range(o, o + 4))
            same = all(i in dwild or rom[i] == data[soff + i] for i in range(n))
            slot.update(sym=f"{r['sym'] or sec.name}+0x{soff:x}", how="local-data-content")
            if same:
                slot["verdict"] = "OK"
            else:
                slot.update(verdict="UNRESOLVED",
                            why=f"local {sec.name} bytes differ from ROM at 0x{found:08x} (string/table content?)")
            continue
        s, how = index.resolve(cpu, r["sym"])
        if s is None:
            slot.update(verdict="UNRESOLVED", why=how)
            continue
        want = {(a + A) & 0xFFFFFFFF if rtype in (R_ARM_ABS32, R_ARM_REL32) else a for a in s}
        slot.update(want=min(want), how=how)
        if how == "addr-suffix" and len(s) == 1:
            real = index.real_at[cpu].get(next(iter(s)))
            if real and r["sym"] not in real:
                # rulebook 10.1.20: right address, but the link goes by name
                slot["stale"] = sorted(real)[0]
        if rtype in (R_ARM_ABS32, R_ARM_REL32):
            ok = any(found in (w, w | 1) for w in want)
        else:
            ok = any((found & ~1) == (w & ~1) or (kind == "thumb-blx" and found == (w & ~3)) for w in want)
        if ok and len(want) > 1:
            slot["want"] = found
        slot["verdict"] = "OK" if ok else "WRONG-TARGET"
    vs = {s["verdict"] for s in slots}
    verdict = "WRONG-TARGET" if "WRONG-TARGET" in vs else "UNRESOLVED" if "UNRESOLVED" in vs else "TARGETS-OK"
    return {"verdict": verdict, "slots": slots}


def match_markers(elf, mks):
    """{(module, addr): obj function tuple} for markers some object function
    byte-matches at its address (relocation slots wildcarded)."""
    funcs = obj_functions(elf)
    out = {}
    for module, addr, name in mks:
        cands = sorted(funcs, key=lambda f: f[0] != name)
        for f in cands:
            if f in out.values():
                continue
            sec = elf.get_section(f[1])
            code = sec.data()[f[2]:f[2] + f[3]]
            tgt = rom_read(cpu_of(module), addr, len(code))
            if tgt is None:
                continue
            if bytes_match(code, tgt, wildcard(func_relocs(elf, f[1], f[2], f[3]))):
                out[(module, addr)] = f
                break
    return out


def check_file(path, index, versions=None, cpu=None):
    """[{file, module, addr, name, link, verdict, version, slots}] for every function the file defines."""
    import pr_linkcheck as P
    p = REPO / path if not pathlib.Path(path).is_absolute() else pathlib.Path(path)
    text = p.read_text(encoding="utf-8", errors="replace")
    cpu = cpu or S.cpu_of_path(p)
    mks = markers(p, text, cpu)
    rel = str(path).replace("\\", "/")
    if not mks:
        return [{"file": rel, "module": None, "addr": None, "name": None,
                 "verdict": "UNRESOLVED", "slots": [],
                 "detail": f"defines no function with a row in config/{cpu}/symbols.txt"}]
    parked = S.parked_functions(p, text, cpu)   # a NONMATCHING line parks the next function only
    parked_rows = [{"file": rel, "module": m, "addr": a, "name": n, "verdict": "PARKED", "slots": [],
                    "detail": "NONMATCHING function, not checked"} for m, a, n in mks if n in parked]
    mks = [mk for mk in mks if mk[2] not in parked]
    if not mks:
        return parked_rows
    found, ver, elf_of = {}, {}, {}
    for v in versions or M.PINNED:
        for flags in P.resolve_flags(p, text, mks[0][0]):
            obj = M.compile_c(p, v, flags)
            if obj is None:
                continue
            elf = ELFFile(io.BytesIO(obj))
            got = match_markers(elf, [mk for mk in mks if (mk[0], mk[1]) not in found])
            for k, f in got.items():
                found[k], ver[k], elf_of[k] = f, v, elf
            if len(found) == len(mks):
                break
        if len(found) == len(mks):
            break
    out = []
    for module, addr, name in mks:
        row = {"file": rel, "module": module, "addr": addr, "name": name, "slots": []}
        f = found.get((module, addr))
        if f is None:
            row.update(verdict="NOMATCH", detail="no object function byte-matches this function; targets not checked")
        else:
            elf = elf_of[(module, addr)]
            local = {found[k][0]: k[1] for k in found if elf_of[k] is elf}
            index.learn(cpu_of(module), f[0], addr)
            row.update(check_function(elf, f, module, addr, index, local))
            row.update(link=f[0], version=ver[(module, addr)])
        out.append(row)
    return out + parked_rows


def fmt_slot(s):
    base = f"+0x{s['off']:x} {s['sym']}"
    if s["verdict"] == "WRONG-TARGET":
        return f"{base}: expected 0x{s['want']:08x} ({s.get('how')}), ROM has 0x{s['got']:08x}"
    if s["verdict"] == "UNRESOLVED":
        return f"{base}: {s.get('why')}"
    stale = f"; STALE NAME, now called {s['stale']}" if s.get("stale") else ""
    return f"{base} -> 0x{s['got']:08x} ({s.get('how')}){stale}"


def summary_line(row):
    """One short phrase for gate output, e.g. 'relocs TARGETS-OK (5 slots)'."""
    n = len(row["slots"])
    bad = [s for s in row["slots"] if s["verdict"] != "OK" or s.get("stale")]
    msg = f"relocs {row['verdict']} ({n} slot{'s' if n != 1 else ''})"
    if bad:
        msg += ": " + "; ".join(fmt_slot(s) for s in bad[:4]) + (" ..." if len(bad) > 4 else "")
    return msg


def files_from_args(args):
    if args.files:
        return [f for f in args.files if f.endswith((".c", ".cpp"))]
    if args.base:
        out = subprocess.run(["git", "diff", "--name-only", "--diff-filter=AMR", f"{args.base}", "--", "src"],
                             cwd=REPO, capture_output=True, text=True, check=True).stdout
        return [p for p in out.split() if p.endswith((".c", ".cpp")) and (REPO / p).is_file()]
    return sorted(str(p.relative_to(REPO)).replace("\\", "/") for p in (REPO / "src").rglob("*")
                  if p.suffix in (".c", ".cpp"))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group()
    g.add_argument("--files", nargs="+")
    g.add_argument("--base", help="check src files changed since this commit (incl. uncommitted)")
    g.add_argument("--all", action="store_true", help="every file in src/ (the default)")
    ap.add_argument("-v", "--verbose", action="store_true", help="print every slot, not only bad ones")
    ap.add_argument("--json")
    ap.add_argument("--fail", action="store_true", help="exit 1 if any function is WRONG-TARGET")
    args = ap.parse_args()

    index = Index()
    files = files_from_args(args)
    if not files:
        print("no src files to check")
        return 0
    rows = []
    for i, f in enumerate(files, 1):
        for row in check_file(f, index):
            rows.append(row)
            a = f"0x{row['addr']:08x}" if row["addr"] is not None else "?"
            print(f"{row['verdict']:13s} {row['file']} {row['module']} {a} {row['name']}"
                  + (f" [links as {row['link']}]" if row.get("link") and row["link"] != row["name"] else ""))
            for s in row["slots"]:
                if args.verbose or s["verdict"] != "OK" or s.get("stale"):
                    print(f"      {s['verdict']:12s} {fmt_slot(s)}")
            if row.get("detail") and row["verdict"] != "TARGETS-OK":
                print(f"      {row['detail']}")
        sys.stdout.flush()
    index.save_linkmap()
    counts = {}
    for r in rows:
        counts[r["verdict"]] = counts.get(r["verdict"], 0) + 1
    nslots = sum(len(r["slots"]) for r in rows)
    nstale = sum(1 for r in rows for s in r["slots"] if s.get("stale"))
    print(f"\n{len(files)} file(s), {len(rows)} function(s), {nslots} reloc slot(s): "
          + ", ".join(f"{k} {v}" for k, v in sorted(counts.items()))
          + (f"; {nstale} slot(s) use a stale placeholder name (right address, renamed since)" if nstale else ""))
    if args.json:
        pathlib.Path(args.json).write_text(json.dumps(rows, indent=1))
    if args.fail and counts.get("WRONG-TARGET"):
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
