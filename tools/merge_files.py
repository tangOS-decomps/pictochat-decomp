"""Build whole original source files from one-function files, or add a new match to
its whole file. config/file_map.json says which file every function belongs to.

    python tools/merge_files.py --entry src/arm9/sdk/os/os_mutex.c        # one map entry
    python tools/merge_files.py --all [--dir src/arm9/sdk/] [--confidence certain,high]
    python tools/merge_files.py --add scratch/FUN_02331234.c [--cpu arm9]  # one new match
    (--dry-run: build and verify, then put everything back)

--entry / --all take every member of a map entry that is matched today, each of which
must sit alone in its own one-function file (or already in the entry's file), and
writes the entry's file with all of them in ROM-ascending order (mwccarm 2.0/sp1 emits
functions in source order; tools/pr_linkcheck.py fails ORDER otherwise). An entry with
a matched member anywhere else (inside another multi-function file) is not touched and
is reported. Unmatched members are simply absent; a later --add slots them in.

--add takes a file that defines exactly one function (a fresh match, or a parked
NONMATCHING one) and inserts it into its mapped file at its ROM position, creating the
file when it does not exist yet. A parked copy of the same function (in the mapped
file, or a one-function file) is replaced. tools/ledger.py bank() calls this for every
mapped function, so land.py and nonmatching.py put new work into whole files too.

The recipe (run tu1129's pilot, out/map/pilot.py, adapted):
  * `#include` lines are hoisted to the top, each once, in first-seen order (an
    include inside an #if stays where it is);
  * everything else of a member (comments, declarations, statics, macros, pragmas, the
    function) stays together in its original order; a declaration, macro or static
    helper an earlier member already has (same code, comments ignored) is dropped, and
    a prototype of a function the file defines earlier is dropped;
  * a member with `#pragma` lines is wrapped in `#pragma push` / `#pragma pop`;
  * one `// flags:` line, always written, from the command line most members verify
    with (pr_linkcheck reports it); a member whose own command line differs gets
    `#pragma thumb on|off` / `#pragma optimize_for_size on|off` inside its push/pop
    ONLY if it fails without them (the map lane found most opt differences make no
    difference to the bytes).
Then the result is checked with tools/pr_linkcheck.py (bytes, relocation targets,
ORDER, DECLS, NOPROTO) and the placement rules (tools/check_placement.py); on any
failure the entry is rolled back (files restored, nothing staged). On success the old
one-function files are deleted and the change is staged (git add -A), and each moved
member's match credit is written to attribution.json `functions` so tools/chaos_db_ci.py
keeps crediting whoever matched it rather than whoever merged the file.
"""
import argparse
import collections
import json
import os
import pathlib
import re
import subprocess
import sys
import tempfile

REPO = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
import symnames as S  # noqa: E402

_INCLUDE = re.compile(r"^\s*#\s*include\b")
_IF = re.compile(r"^\s*#\s*if")
_ENDIF = re.compile(r"^\s*#\s*endif\b")
_PRAGMA = re.compile(r"^\s*#\s*pragma\b")
_PUSH = re.compile(r"^\s*#\s*pragma\s+push\b")
_POP = re.compile(r"^\s*#\s*pragma\s+pop\b")
_FLAGS = re.compile(r"^//\s*flags:")
_OPT = re.compile(r"-O\d[\w,]*")


class Refused(Exception):
    pass


def log(*a):
    print(*a, flush=True)


# ---------------------------------------------------------------- reading members

def norm(s):
    return " ".join(s.split())


def mode_opt(flags):
    """('thumb'|'arm', '-O4,p'...) of a full mwccarm command line."""
    m = _OPT.search(flags)
    return ("thumb" if " -thumb" in f" {flags}" else "arm", m.group(0) if m else "-O4,p")


def flags_line(mode, opt):
    return f"// flags: {opt}" + (" -noThumb" if mode == "arm" else "")


class Unit:
    """One member's text, split for merging."""

    def __init__(self, name, cpu, text, origin, flags, parked):
        if text.startswith("//cpp"):
            raise Refused(f"{name}: C++ (//cpp) sources are not merged by this tool")
        self.name, self.cpu, self.origin, self.parked = name, cpu, origin, parked
        self.mode, self.opt = mode_opt(flags)
        self.includes, self.body = [], []     # body: [(kind, lines, key, names)]
        lines = text.replace("\r\n", "\n").split("\n")
        blank = S._blank(text.replace("\r\n", "\n")).split("\n")
        cond = 0
        for c in S.top_level_chunks(text.replace("\r\n", "\n")):
            seg = lines[c["start"]:c["end"] + 1]
            bseg = blank[c["start"]:c["end"] + 1]
            first = seg[0]
            if c["kind"] == "comment" and _FLAGS.match(first.strip()):
                continue
            if c["kind"] == "pp":
                if _IF.match(first):
                    cond += 1
                elif _ENDIF.match(first):
                    cond -= 1
                elif cond == 0 and _INCLUDE.match(first):
                    if norm(first) not in (norm(i) for i in self.includes):
                        self.includes.append(first.strip())
                    continue
                key = ("pp", norm(" ".join(seg)))
            elif c["kind"] in ("code", "func"):
                key = (c["kind"], norm(" ".join(bseg)))
            else:
                key = (c["kind"], norm(" ".join(seg)))
            self.body.append((c["kind"], seg, key, c["names"]))
        while self.body and self.body[0][0] == "blank":
            self.body.pop(0)
        while self.body and self.body[-1][0] == "blank":
            self.body.pop()
        self.has_pragma = any(k == "pp" and _PRAGMA.match(seg[0]) for k, seg, _, _ in self.body)


def proto_name(code_key):
    """Function name when a code chunk is one prototype, else None."""
    stmt = code_key[1]
    if stmt.count(";") != 1 or "{" in stmt:
        return None
    import check_decls
    return check_decls._decl_name(stmt)


# ---------------------------------------------------------------- building

def parse_existing(text):
    """(lines, chunks, blank lines) of an existing whole file."""
    t = text.replace("\r\n", "\n")
    return t.split("\n"), S.top_level_chunks(t), S._blank(t).split("\n")


def existing_keys(lines, chunks, blank):
    keys = set()
    for c in chunks:
        seg = lines[c["start"]:c["end"] + 1]
        if c["kind"] in ("code", "func"):
            keys.add((c["kind"], norm(" ".join(blank[c["start"]:c["end"] + 1]))))
        elif c["kind"] == "pp":
            keys.add(("pp", norm(" ".join(seg))))
    return keys


def insert_unit(text, unit, addr_of, emulate, base):
    """`text` (a whole file, maybe empty) with `unit` inserted at its ROM position."""
    lines, chunks, blank = parse_existing(text) if text.strip() else ([], [], [])
    if text.strip():
        if lines and lines[-1] == "":
            lines = lines[:-1]
    keys = existing_keys(lines, chunks, blank) if lines else set()
    defined = {}       # row function name -> chunk index
    for k, c in enumerate(chunks):
        for nm in c["names"]:
            if nm in addr_of:
                defined[nm] = k
    me = addr_of[unit.name]
    before = [nm for nm in defined if addr_of[nm] < me]
    prev = max(before, key=lambda nm: addr_of[nm]) if before else None

    # where the header (flags line, top-level includes, blanks) ends
    hdr_end = -1
    inc_last = -1
    for k, c in enumerate(chunks):
        first = lines[c["start"]]
        if c["kind"] == "blank" or (c["kind"] == "comment" and _FLAGS.match(first.strip())):
            hdr_end = c["end"]
            continue
        if c["kind"] == "pp" and _INCLUDE.match(first):
            hdr_end = inc_last = c["end"]
            continue
        break
    # insertion line: after the previous member's definition (and its #pragma pop, and
    # out of any push/pop region still open there), or after the header
    def is_pp(c, rx):
        return c["kind"] == "pp" and rx.match(lines[c["start"]])

    if prev is not None:
        k = defined[prev]
        at = chunks[k]["end"]
        # still inside the previous member's #pragma push? then go past its #pragma pop
        depth = sum(1 if is_pp(c, _PUSH) else -1 if is_pp(c, _POP) else 0 for c in chunks[:k + 1])
        j = k + 1
        while depth > 0 and j < len(chunks):
            c = chunks[j]
            depth += 1 if is_pp(c, _PUSH) else -1 if is_pp(c, _POP) else 0
            at = c["end"]
            j += 1
    else:
        at = hdr_end

    # the unit's own text, deduplicated against the file
    earlier = {nm for nm in defined if prev is not None and defined[nm] <= defined[prev]}
    local_names = {}
    for c in chunks:
        if c["kind"] == "func":
            local_names.update({nm: norm(" ".join(blank[c["start"]:c["end"] + 1]))
                                for nm in c["names"] if nm not in addr_of})
    out = []
    for kind, seg, key, names in unit.body:
        if kind in ("code", "func", "pp") and key in keys and not (kind == "pp" and _PRAGMA.match(seg[0])):
            if kind == "func" and any(nm in addr_of for nm in names):
                raise Refused(f"{unit.name}: the file already defines {names}")
            continue
        if kind == "code":
            pn = proto_name(key)
            if pn and pn in earlier:
                continue
        if kind == "func":
            for nm in names:
                if nm not in addr_of and nm in local_names and local_names[nm] != key[1]:
                    raise Refused(f"{unit.name}: static helper {nm} is defined differently by "
                                  "another member of this file; make them one helper first")
        out.extend(seg)
    # emulate: {name: {"mode", "opt"}} (which of the member's own command-line settings
    # to restate as pragmas), or a plain set of names meaning both
    kinds = (emulate.get(unit.name, set()) if isinstance(emulate, dict)
             else {"mode", "opt"} if unit.name in emulate else set())
    wrap = unit.has_pragma or bool(kinds)
    block = []
    if wrap:
        block.append("#pragma push")
        if kinds:
            own_mode = any(k == "pp" and re.match(r"\s*#\s*pragma\s+thumb\b", seg[0])
                           for k, seg, _, _ in unit.body)
            if "mode" in kinds and unit.mode != base[0] and not own_mode:
                block.append("#pragma thumb " + ("on" if unit.mode == "thumb" else "off"))
            if "opt" in kinds and unit.opt != base[1]:
                if unit.opt.endswith(",s"):
                    block.append("#pragma optimize_for_size on")
                elif unit.opt.endswith(",p"):
                    block.append("#pragma optimize_for_size off")
    block += out
    if wrap:
        block.append("#pragma pop")

    if not lines:
        head = [flags_line(*base)] + unit.includes
        return "\n".join(head + [""] + block) + "\n"

    new_inc = [i for i in unit.includes
               if norm(i) not in {norm(lines[c["start"]]) for c in chunks
                                  if c["kind"] == "pp" and _INCLUDE.match(lines[c["start"]])}]
    res = list(lines)
    ins = at + 1
    res[ins:ins] = [""] + block + ([""] if ins < len(res) and res[ins].strip() else [])
    if new_inc:
        pos = (inc_last + 1) if inc_last >= 0 else (hdr_end + 1 if hdr_end >= 0 else 0)
        if inc_last < 0 and pos > 0 and res[pos - 1].strip() == "" and pos - 1 >= 0:
            pos -= 1
        res[pos:pos] = new_inc
    # collapse runs of blank lines the splice may leave
    clean = []
    for ln in res:
        if ln.strip() == "" and clean and clean[-1].strip() == "":
            continue
        clean.append(ln)
    while clean and clean[-1].strip() == "":
        clean.pop()
    return "\n".join(clean) + "\n"


def file_base(text, cpu):
    """(mode, opt) a whole file's `// flags:` line gives."""
    import pr_linkcheck as P
    module = "arm7" if cpu == "arm7" else "main"
    return mode_opt(P.resolve_flags(pathlib.Path("x.c"), text, module)[0])


def build(existing, units, addr_of, emulate, base):
    text = existing or ""
    if text.strip() and not re.search(r"^// flags: ", text, re.M):
        # pin the existing file's command line before adding to it
        text = flags_line(*base) + "\n" + text
    for u in sorted(units, key=lambda u: addr_of[u.name]):
        text = insert_unit(text, u, addr_of, emulate, base)
    return text


def remove_function(text, name, cpu):
    """`text` without `name`'s definition and the NONMATCHING comment block that parks
    it (a parked copy being replaced by a match)."""
    lines, chunks, _ = parse_existing(text)
    k = next(i for i, c in enumerate(chunks) if name in c["names"])
    drop = set(range(chunks[k]["start"], chunks[k]["end"] + 1))
    j = k - 1
    while j >= 0 and chunks[j]["kind"] in ("comment", "blank"):
        drop.update(range(chunks[j]["start"], chunks[j]["end"] + 1))
        j -= 1
    # the NONMATCHING block itself, if a static helper sits between it and the definition
    for i, c in enumerate(chunks[:k]):
        if c["kind"] == "comment" and S.NONMATCHING_RE.match(lines[c["start"]]):
            nxt = next((cc for cc in chunks[i + 1:] if cc["kind"] == "func"
                        and any(n in S.symbol_rows(cpu) for n in cc["names"])), None)
            if nxt is chunks[k]:
                m = i
                while m < len(chunks) and chunks[m]["kind"] == "comment":
                    drop.update(range(chunks[m]["start"], chunks[m]["end"] + 1))
                    m += 1
    return "\n".join(l for i, l in enumerate(lines) if i not in drop)


# ---------------------------------------------------------------- verification

_IDX = None


def verify_one(rel, cpu, quiet=True):
    """(reports, bad) from pr_linkcheck.run on one file."""
    import pr_linkcheck as P
    global _IDX
    if _IDX is None:
        _IDX = P.build_symbol_index()
    lines = []
    reps, bad = P.run([rel], cpu=cpu, idx=_IDX, out=lines.append)
    if not quiet:
        for ln in lines:
            log(ln)
    return reps, bad, lines


def member_flags(rel, name, cpu):
    """(flags, parked) a member verifies with in its own file, or Refused."""
    import pr_linkcheck as P
    global _IDX
    if _IDX is None:
        _IDX = P.build_symbol_index()
    reps = P.check_file(rel, _IDX, cpu=cpu)
    r = next((r for r in reps if r.get("symbol") == name), None)
    if r is None:
        # a C++ method links under another name; take the report at its address
        addr = S.symbol_rows(cpu)[name]["addr"]
        r = next((r for r in reps if r.get("addr") == f"0x{addr:08x}"), None)
    if r is None:
        raise Refused(f"{name}: pr_linkcheck gave no report for it in {rel}")
    if r["verdict"] == "VERIFIED":
        return r["flags"], False
    if r["verdict"] == "PARKED":
        text = (REPO / rel).read_text(encoding="utf-8") if not pathlib.Path(rel).is_absolute() \
            else pathlib.Path(rel).read_text(encoding="utf-8")
        module = "arm7" if cpu == "arm7" else "main"
        return P.resolve_flags(pathlib.Path(rel), text, module)[0], True
    raise Refused(f"{name}: does not verify in its own file {rel} ({r['verdict']}: {r.get('detail')})")


def placement_problems(rel, cpu):
    import check_placement as CP
    p = REPO / rel
    text = p.read_text(encoding="utf-8")
    out = CP.function_problems(p, cpu, text)
    out += CP.map_problems(rel, cpu, p.parent == REPO / "src" / cpu, S.file_functions(p, text, cpu), REPO)
    stem = p.stem
    for q in (REPO / "src" / cpu).rglob(stem + ".*"):
        if q.suffix in (".c", ".cpp") and q != p:
            out.append(f"stem {stem} also used by {q.relative_to(REPO).as_posix()}")
    return out


# ---------------------------------------------------------------- credit

_CREDIT = None


def credit_of(rel, module, addr):
    """The login tools/chaos_db_ci.py credits today for a function in `rel`."""
    global _CREDIT
    import chaos_db_ci as C
    if _CREDIT is None:
        _CREDIT = (C.attribution_overrides(), C.function_credits(), C.match_finishers(),
                   C.first_matchers(), C.identity_aliases())
    ov, fc, fin, first, al = _CREDIT
    who = (ov.get(rel) or fc.get(f"{module}:0x{addr:08x}") or fin.get(rel) or first.get(rel))
    return al.get(who.lower(), who) if who else None


def git_user_handle():
    import chaos_db_ci as C
    r = subprocess.run(["git", "config", "user.email"], cwd=REPO, capture_output=True, text=True)
    n = subprocess.run(["git", "config", "user.name"], cwd=REPO, capture_output=True, text=True)
    h = C._handle_from(n.stdout.strip(), r.stdout.strip())
    return C.identity_aliases().get(h.lower(), h) if h else None


def record_credits(credits, stage=True):
    """Merge {key: login} into attribution.json `functions` (existing keys win)."""
    if not credits:
        return
    p = REPO / "attribution.json"
    data = json.loads(p.read_text(encoding="utf-8")) if p.is_file() else {}
    fn = data.setdefault("functions", {})
    changed = False
    for k, v in credits.items():
        if v and k not in fn:
            fn[k] = v
            changed = True
    if changed:
        data["functions"] = dict(sorted(fn.items()))
        p.write_text(json.dumps(data, indent=1, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
        if stage:
            git(["add", "--", "attribution.json"])


def git(args):
    return subprocess.run(["git", *args], cwd=REPO, capture_output=True, text=True)


# ---------------------------------------------------------------- operations

class Index:
    """name -> repo-relative path of the file defining it, per CPU (kept current)."""

    def __init__(self):
        self.by = {c: {} for c in S.CPUS}
        self.count = {}
        for p in S.src_files():
            cpu = S.cpu_of_path(p)
            rel = p.relative_to(REPO).as_posix()
            fns = S.file_functions(p, cpu=cpu)
            self.count[rel] = len(fns)
            for f in fns:
                self.by[cpu][f[0]] = rel

    def refresh(self, rels):
        for rel in rels:
            p = REPO / rel
            for cpu in S.CPUS:
                for nm in [n for n, r in self.by[cpu].items() if r == rel]:
                    del self.by[cpu][nm]
            self.count.pop(rel, None)
            if p.is_file():
                cpu = S.cpu_of_path(p)
                fns = S.file_functions(p, cpu=cpu)
                self.count[rel] = len(fns)
                for f in fns:
                    self.by[cpu][f[0]] = rel


def apply(entry, units, removals, idx, dry_run=False, credits=None, replace=(), stage=True):
    """Write `entry`'s file with `units` added (and `replace` names taken out first),
    verify, then delete `removals` (one-function files) or roll everything back.
    stage=False leaves the result unstaged (ledger.bank). -> list of report lines.
    Raises Refused on failure (after rollback)."""
    cpu, rel = entry["cpu"], entry["path"]
    path = REPO / rel
    rows = S.symbol_rows(cpu)
    addr_of = {nm: rows[nm]["addr"] for nm in S.map_members(entry) if nm in rows}
    for u in units:
        addr_of.setdefault(u.name, rows[u.name]["addr"])
    existed = path.is_file()
    orig_bytes = path.read_bytes() if existed else None
    orig = orig_bytes.decode("utf-8").replace("\r\n", "\n") if existed else None
    start = orig
    for nm in replace:
        start = remove_function(start, nm, cpu)
    if start is not None and start.strip():
        base = file_base(start, cpu)   # an existing whole file keeps its command line
    else:
        cnt = collections.Counter((u.mode, u.opt) for u in sorted(units, key=lambda u: addr_of[u.name]))
        base = cnt.most_common(1)[0][0]
    backups = {r: (REPO / r).read_bytes() for r in removals}   # exact bytes (CRLF kept)

    def rollback():
        if existed:
            path.write_bytes(orig_bytes)
        elif path.is_file():
            path.unlink()
            for d in [path.parent, *path.parent.parents]:
                if d == REPO / "src" / cpu or d == REPO / "src":
                    break
                try:
                    d.rmdir()
                except OSError:
                    break
        for r, t in backups.items():
            if not (REPO / r).is_file():
                (REPO / r).write_bytes(t)

    emulate = {}          # name -> {"mode", "opt"}: own settings restated as pragmas
    notes = []
    tried = set()

    def add(names, kind):
        for n in names:
            emulate.setdefault(n, set()).add(kind)

    for attempt in range(8):
        text = build(start, units, addr_of, emulate, base)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
        reps, bad, lines = verify_one(rel, cpu)
        if not bad:
            break
        failing = {r["symbol"] for r in reps if r["verdict"] in ("NO-REPRO", "COMPILE-FAIL")}
        compile_fail = any(r["verdict"] == "COMPILE-FAIL" for r in reps)
        has = lambda n, k: k in emulate.get(n, ())  # noqa: E731
        # A whole-file compile failure names no member. The one cause a member's own
        # command line explains is code for the other instruction set (an ARM `asm`
        # function in a Thumb file): give the members whose mode differs their
        # `#pragma thumb` and try again.
        mode_all = {u.name for u in units if u.mode != base[0] and not has(u.name, "mode")}
        if compile_fail and mode_all and "compile" not in tried:
            tried.add("compile")
            add(mode_all, "mode")
            notes.append(f"  #pragma thumb added for {', '.join(sorted(mode_all))} "
                         f"(the file does not compile under `{flags_line(*base)}` without it)")
            continue
        if compile_fail:
            break
        # A member that fails gets its own instruction set first, and its own
        # optimisation setting only if it still fails (each only when it differs).
        # Repeated while it helps: restating one member's setting can change how a
        # later member that calls it compiles.
        mode_need = {u.name for u in units
                     if u.name in failing and u.mode != base[0] and not has(u.name, "mode")}
        if mode_need:
            add(mode_need, "mode")
            notes.append(f"  #pragma thumb added for {', '.join(sorted(mode_need))} "
                         f"(they fail under the file's `{flags_line(*base)}` without it)")
            continue
        opt_need = {u.name for u in units
                    if u.name in failing and u.opt != base[1] and not has(u.name, "opt")}
        if opt_need:
            add(opt_need, "opt")
            notes.append(f"  #pragma optimize_for_size added for {', '.join(sorted(opt_need))} "
                         f"(they fail under the file's `{flags_line(*base)}` without it)")
            continue
        break
    if bad:
        rollback()
        raise Refused(f"{rel}: pr_linkcheck failed, rolled back:\n" + "\n".join(
            ln for ln in lines if ln.strip() and not ln.lstrip().startswith("ok ")))
    want = {u.name for u in units}
    got = {r["symbol"]: r["verdict"] for r in reps if r.get("symbol")}
    missing = [n for n in want if got.get(n) not in ("VERIFIED", "PARKED")]
    if missing:
        rollback()
        raise Refused(f"{rel}: no VERIFIED/PARKED report for {missing}; rolled back")

    for r in removals:
        (REPO / r).unlink()
    probs = placement_problems(rel, cpu)
    if probs:
        rollback()
        raise Refused(f"{rel}: placement problems, rolled back: " + "; ".join(probs))
    out = [f"{rel}: {len(units)} function(s) in, {sum(1 for r in reps if r['verdict'] == 'VERIFIED')} "
           f"VERIFIED, {sum(1 for r in reps if r['verdict'] == 'PARKED')} PARKED, ORDER ok, "
           f"`{flags_line(*base)}`"] + notes
    if dry_run:
        rollback()
        out[0] += " (dry run: rolled back)"
        return out
    if stage:
        res = git(["add", "-A", "--", rel, *removals])
        if res.returncode:
            out.append(f"  ! git add failed: {res.stderr.strip()}")
    record_credits(credits or {}, stage)
    idx.refresh([rel, *removals])
    return out


def merge_entry(entry, idx, dry_run=False):
    cpu, rel = entry["cpu"], entry["path"]
    rows = S.symbol_rows(cpu)
    members = sorted((nm for nm in S.map_members(entry) if nm in rows), key=lambda nm: rows[nm]["addr"])
    units, removals, credits, problems = [], [], {}, []
    for nm in members:
        where = idx.by[cpu].get(nm)
        if where is None or where == rel:
            continue
        if idx.count.get(where, 0) != 1:
            problems.append(f"{nm} sits in {where}, which defines {idx.count.get(where)} functions "
                            "(not a one-function file)")
            continue
        if pathlib.PurePosixPath(where).parent != pathlib.PurePosixPath("src", cpu):
            problems.append(f"{nm} sits in {where}, another whole file")
            continue
        text = (REPO / where).read_text(encoding="utf-8")
        flags, parked = member_flags(where, nm, cpu)
        units.append(Unit(nm, cpu, text, where, flags, parked))
        removals.append(where)
        r = rows[nm]
        who = credit_of(where, r["module"], r["addr"])
        if who:
            credits[f"{r['module']}:0x{r['addr']:08x}"] = who
    if problems:
        raise Refused(f"{rel}: not touched: " + "; ".join(problems))
    if not units:
        return [f"{rel}: nothing to merge ("
                + ("already whole" if (REPO / rel).is_file() else "no matched member") + ")"]
    return apply(entry, units, removals, idx, dry_run, credits)


def add_file(src, idx, cpu=None, dry_run=False, credit=True, stage=True):
    """Insert the one function `src` defines into its mapped file."""
    src = pathlib.Path(src)
    full = src if src.is_absolute() else (pathlib.Path.cwd() / src)
    full = full.resolve()
    cpu = cpu or S.cpu_of_path(full)
    text = full.read_text(encoding="utf-8")
    fns = S.file_functions(full, text, cpu)
    if len(fns) != 1:
        raise Refused(f"{src}: defines {len(fns)} functions with a row; --add takes exactly one")
    name, module, addr, _ = fns[0]
    entry = S.mapped_entry(cpu, name)
    if entry is None:
        raise Refused(f"{name}: no entry in config/file_map.json; add one (with its evidence) first")
    try:
        srel = full.relative_to(REPO).as_posix()
    except ValueError:
        srel = None
    removals, replace = [], []
    where = idx.by[cpu].get(name)
    if where is not None and where != srel:
        wtext = (REPO / where).read_text(encoding="utf-8")
        parked = name in S.parked_functions(REPO / where, wtext, cpu)
        if not parked:
            raise Refused(f"{name} is already matched in {where}")
        if where == entry["path"]:
            replace.append(name)
        elif idx.count.get(where) == 1:
            removals.append(where)
        else:
            raise Refused(f"{name} is parked inside {where}; replace it there by hand")
    if srel is not None and srel != entry["path"] and srel.startswith("src/"):
        removals.append(srel)
    # verify the candidate on its own first (outside src/, so no duplicate definitions)
    with tempfile.TemporaryDirectory() as td:
        tmp = pathlib.Path(td) / "src" / cpu / full.name
        tmp.parent.mkdir(parents=True)
        tmp.write_text(text, encoding="utf-8", newline="\n")
        flags, parked = member_flags(str(tmp), name, cpu)
    unit = Unit(name, cpu, text, srel or str(full), flags, parked)
    credits = {}
    if credit:
        who = credit_of(srel, module, addr) if srel else None
        who = who or git_user_handle()
        if who:
            credits[f"{module}:0x{addr:08x}"] = who
    return apply(entry, [unit], removals, idx, dry_run, credits, replace, stage)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--entry", nargs="+", help="map entry path(s), e.g. src/arm9/sdk/os/os_mutex.c")
    g.add_argument("--all", action="store_true", help="every map entry (filter with --dir/--confidence)")
    g.add_argument("--add", nargs="+", help="one-function file(s) to insert into their mapped files")
    ap.add_argument("--dir", default=None, help="with --all: only entries whose path starts with this")
    ap.add_argument("--confidence", default=None, help="with --all: comma list (certain,high,guess)")
    ap.add_argument("--cpu", choices=S.CPUS, default=None, help="with --add: CPU when the path does not say")
    ap.add_argument("--dry-run", action="store_true", help="build and verify, then put everything back")
    args = ap.parse_args()

    os.chdir(REPO)
    idx = Index()
    ok = failed = 0
    if args.add:
        for f in args.add:
            try:
                for ln in add_file(f, idx, args.cpu, args.dry_run):
                    log(ln)
                ok += 1
            except Refused as e:
                log(f"REFUSED {f}: {e}")
                failed += 1
    else:
        if args.all:
            confs = set(args.confidence.split(",")) if args.confidence else None
            entries = [e for e in S.map_entries()
                       if (not args.dir or e["path"].startswith(args.dir))
                       and (confs is None or e.get("confidence") in confs)]
        else:
            entries = []
            for p in args.entry:
                e = S.entry_for_path(pathlib.PurePosixPath(p.replace("\\", "/")).as_posix())
                if e is None:
                    log(f"REFUSED {p}: not a path in config/file_map.json")
                    failed += 1
                else:
                    entries.append(e)
        for e in entries:
            try:
                for ln in merge_entry(e, idx, args.dry_run):
                    log(ln)
                ok += 1
            except Refused as ex:
                log(f"REFUSED {ex}")
                failed += 1
    log(f"\n{ok} done, {failed} refused")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
