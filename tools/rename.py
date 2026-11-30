"""Rename one function everywhere, or replay a naming sheet (rulebook 13.2.20).

One rename touches: the definition, every extern declaration, call and comment
mention in src/ (that CPU's half) and include/, the row in
config/<cpu>/symbols.txt, the name in config/file_map.json, and the file name when
a one-function file directly in src/<cpu>/ is named after the old name
(FUN_<addr>.c -> <new>.c; if <new>.c/.cpp already exists the file becomes
<new>_<addr>.<ext>, the collision rule in notes/matching-style.md). A whole file in a
subfolder is named after its topic and keeps its name. Matching is by
whole identifier, so FUN_02320c74 never touches FUN_02320c740 or G_02320c74.

    python tools/rename.py FUN_0232abcd ChatRoom_SendLine            # dry run
    python tools/rename.py FUN_0232abcd ChatRoom_SendLine --apply --evidence "..."
    python tools/rename.py --sheet names.tsv                         # dry run a sheet
    python tools/rename.py --sheet names.tsv --apply

Sheet lines (tab separated, '#' comments and an `addr` header line skipped):
    addr<TAB>module<TAB>old_name<TAB>new_name<TAB>kind<TAB>evidence
kind `kept` records a kept placeholder (evidence says what it waits on, 14.4.20):
ledger only, nothing renamed. Every other kind (coined, sdk, msl, ...) is applied.
A line whose row already has new_name only rewrites leftover references to the
old name (callers still using the placeholder, rulebook 10.1.20), or is skipped
when there are none. Same for `rename.py FUN_<addr> <name>` when the row at
<addr> is already <name>: that is how stale caller names get finished.

The row is the only place a function's address lives; a src file is tied to it by
the name it defines (tools/symnames.py file_functions), so the row and the
definition always move together here.

Refuses: a new name that already exists (a symbols.txt row, or any identifier
in src/ or include/), a new name that is not a C identifier, an old name that is not
found, and two sheet lines giving the same new name or renaming the same function.

--apply writes the files, appends to config/names_ledger.tsv (rulebook 8.3.16:
every applied name keeps its evidence), then re-verifies every touched src file with
`pr_linkcheck.py --files ... --fail`. A rename must never change bytes: if that
check fails, rename.py exits 1 and says so (undo with git).
"""
import argparse
import datetime
import pathlib
import re
import subprocess
import sys

import symnames as S

LEDGER = S.CONFIG / "names_ledger.tsv"
LEDGER_HEAD = "date\tmodule\taddr\told_name\tnew_name\tkind\tevidence"
IDENT_RE = re.compile(r"^[A-Za-z_]\w*$")


class Refused(Exception):
    pass


def word_re(name):
    return re.compile(r"(?<![\w$])" + re.escape(name) + r"(?![\w$])")


class Tree:
    """In-memory copy of every file a rename can touch, written out on commit()."""

    def __init__(self):
        self.text = {}       # path -> current text
        self.orig = {}       # path -> original text
        self.moves = {}      # old path -> new path
        self.sym = {}        # cpu -> lines
        self.sym_orig = {}
        for cpu in S.CPUS:
            lines, _ = S.read_symbols(cpu)
            self.sym[cpu] = list(lines)
            self.sym_orig[cpu] = list(lines)
        # config/file_map.json names every member of every whole file: a rename moves
        # the name there too, so the map never points at a name symbols.txt lost.
        import json
        self.fmap = (json.loads(S.FILE_MAP.read_text(encoding="utf-8"))
                     if S.FILE_MAP.is_file() else None)
        self.fmap_changed = False
        self.cpu = {}        # path -> CPU (top folder under src/), filled on demand
        files = S.src_files() + sorted(p for p in (S.REPO / "include").rglob("*")
                                       if p.suffix in (".h", ".hpp", ".inc"))
        for p in files:
            t = p.read_bytes().decode("utf-8", errors="surrogateescape")  # keep CRLF as is
            self.text[p] = t
            self.orig[p] = t

    def rows(self, cpu):
        out = []
        for i, line in enumerate(self.sym[cpu]):
            m = S.SYM_RE.match(line.strip())
            if m:
                out.append({"i": i, "name": m.group(1), "module": m.group(2),
                            "addr": int(m.group(3), 16), "size": int(m.group(4), 16)})
        return out

    def files_for(self, cpu):
        """src files of this CPU plus every include/ file."""
        for p in self.text:
            if p not in self.cpu:
                self.cpu[p] = S.cpu_of_path(p)
        return [p for p in self.text if p.suffix not in (".c", ".cpp") or self.cpu[p] == cpu]

    def name_exists(self, cpu, name):
        if any(r["name"] == name for c in S.CPUS for r in self.rows(c)):
            return "a symbols.txt row"
        rx = word_re(name)
        for p in self.files_for(cpu):
            if rx.search(self.text[p]):
                return str(p.relative_to(S.REPO))
        return None

    def finish(self, old, new, cpu):
        """Rewrite leftover references to `old` once the function is already `new`."""
        touched, rx = [], word_re(old)
        for p in self.files_for(cpu):
            nt = rx.sub(new, self.text[p])
            if nt != self.text[p]:
                self.text[p] = nt
                touched.append(p)
        return touched

    def rename(self, old, new, module=None, addr=None):
        """Apply one rename in memory. Returns (module, addr, touched paths)."""
        if not IDENT_RE.match(new):
            raise Refused(f"'{new}' is not a valid identifier")
        if old == new:
            raise Refused("old and new name are the same")
        # The row is the function: a src file defines that name and nothing else
        # records the address.
        keys = set()
        row = None
        for cpu in S.CPUS:
            for r in self.rows(cpu):
                if r["name"] == old and (module is None or r["module"] == module) \
                        and (addr is None or r["addr"] == addr):
                    keys.add((r["module"], r["addr"]))
        if not keys and module and addr is not None:
            # old name only in source (callers), the row carries another spelling
            raise Refused(f"no symbols.txt row named '{old}' at {module} 0x{addr:08x}")
        if not keys:
            raise Refused(f"'{old}' is not a symbols.txt name")
        if len(keys) > 1:
            raise Refused(f"'{old}' names several functions {sorted(keys)}; pass --module/--addr")
        module, addr = next(iter(keys))
        cpu = S.cpu_of(module)
        where = self.name_exists(cpu, new)
        if where:
            raise Refused(f"new name '{new}' already exists ({where})")
        touched = []
        rx = word_re(old)
        for p in self.files_for(cpu):
            t = self.text[p]
            nt = rx.sub(new, t)
            if nt != t:
                self.text[p] = nt
                touched.append(p)
        for r in self.rows(cpu):
            if r["module"] == module and r["addr"] == addr:
                row = r
                self.sym[cpu][r["i"]] = S.format_row(new, r["module"], r["addr"], r["size"])
        # the name in config/file_map.json
        for e in (self.fmap or {}).get("files", []):
            if e.get("cpu") != cpu:
                continue
            for key in ("functions", "members_unmatched"):
                if old in e.get(key, []):
                    e[key] = [new if n == old else n for n in e[key]]
                    self.fmap_changed = True
        # a one-function file named after the old name (directly in src/<cpu>/; a whole
        # file in a subfolder is named after its topic and keeps its name)
        for p in list(self.text):
            if p.suffix in (".c", ".cpp") and p.stem == old and p.parent == S.SRC / cpu:
                dest = p.with_name(new + p.suffix)
                if any(q.stem == new and q.parent == p.parent for q in self.text) or \
                        dest.exists() or (p.with_name(new + (".c" if p.suffix == ".cpp" else ".cpp"))).exists():
                    dest = p.with_name(f"{new}_{addr:08x}{p.suffix}")
                self.text[dest] = self.text.pop(p)
                self.orig.setdefault(dest, "")
                src0 = next((k for k, v in self.moves.items() if v == p), p)
                self.moves[src0] = dest
                touched = [dest if q == p else q for q in touched]
                if dest not in touched:
                    touched.append(dest)
        return module, addr, touched, row is not None

    def changed_files(self):
        out = []
        moved_to = set(self.moves.values())
        for p, t in self.text.items():
            if p in moved_to or t != self.orig.get(p):
                out.append(p)
        return out

    def commit(self):
        for old, new in self.moves.items():
            r = subprocess.run(["git", "mv", str(old), str(new)], cwd=S.REPO, capture_output=True)
            if r.returncode != 0:  # untracked file
                old.rename(new)
        for p in self.changed_files():
            p.write_bytes(self.text[p].encode("utf-8", errors="surrogateescape"))
        for cpu in S.CPUS:
            if self.sym[cpu] != self.sym_orig[cpu]:
                S.write_symbols(cpu, self.sym[cpu])
        if self.fmap_changed:
            import json
            S.FILE_MAP.write_text(json.dumps(self.fmap, indent=1, ensure_ascii=False) + "\n",
                                  encoding="utf-8", newline="\n")


def read_sheet(path):
    out = []
    for n, line in enumerate(pathlib.Path(path).read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        f = line.split("\t")
        if f[0].strip().lower() == "addr":
            continue
        if len(f) < 6:
            raise SystemExit(f"{path}:{n}: need 6 tab-separated fields "
                             "(addr module old_name new_name kind evidence), got {len(f)}")
        addr, module, old, new, kind = (x.strip() for x in f[:5])
        out.append({"line": n, "addr": int(addr, 16), "module": module, "old": old,
                    "new": new, "kind": kind.lower(), "evidence": "\t".join(f[5:]).strip()})
    return out


def append_ledger(entries):
    new = not LEDGER.is_file()
    with open(LEDGER, "a", encoding="utf-8", newline="\n") as fh:
        if new:
            fh.write(LEDGER_HEAD + "\n")
        today = datetime.date.today().isoformat()
        for e in entries:
            ev = e["evidence"].replace("\t", " ").replace("\n", " ")
            fh.write(f"{today}\t{e['module']}\t0x{e['addr']:08x}\t{e['old']}\t{e['new']}\t{e['kind']}\t{ev}\n")


def reverify(paths):
    src = [str(p.relative_to(S.REPO)).replace("\\", "/") for p in paths
           if p.suffix in (".c", ".cpp") and p.exists()]
    if not src:
        print("no src files touched; nothing to re-verify")
        return True
    print(f"\nre-verifying {len(src)} touched src file(s) with pr_linkcheck ...")
    sys.stdout.flush()
    out = S.REPO / "build" / "rename_reverify.json"
    out.parent.mkdir(exist_ok=True)
    subprocess.run([sys.executable, "tools/pr_linkcheck.py", "--files", *src, "--json", str(out)], cwd=S.REPO)
    import json
    reps = json.loads(out.read_text())
    bytes_bad = [r for r in reps if r["verdict"] in ("NO-REPRO", "COMPILE-FAIL", "NO-TOOLCHAIN", "UNRESOLVED")]
    for r in reps:
        if r["verdict"] == "WRONG-TARGET":
            print(f"  note: {r['file']} {r['symbol']} is WRONG-TARGET with matching bytes. A rename does "
                  "not move relocation targets, so it was there before; fix it separately.")
    for r in bytes_bad:
        print(f"  FAIL: {r['file']} {r['symbol']} {r['verdict']}: {r['detail']}")
    return not bytes_bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("old", nargs="?")
    ap.add_argument("new", nargs="?")
    ap.add_argument("--module")
    ap.add_argument("--addr", type=lambda x: int(x, 16))
    ap.add_argument("--kind", default="coined", help="ledger kind for a single rename (default coined)")
    ap.add_argument("--evidence", default="", help="ledger evidence for a single rename")
    ap.add_argument("--sheet", nargs="+", help="replay one or more naming sheets (TSV), in order")
    ap.add_argument("--apply", action="store_true", help="write files (default: dry run)")
    ap.add_argument("--no-verify", action="store_true", help="skip the pr_linkcheck re-verify")
    args = ap.parse_args()

    if args.sheet:
        items = [dict(it, sheet=sh) for sh in args.sheet for it in read_sheet(sh)]
    elif args.old and args.new:
        items = [{"line": 0, "addr": args.addr, "module": args.module, "old": args.old,
                  "new": args.new, "kind": args.kind, "evidence": args.evidence}]
    else:
        ap.error("give OLD NEW, or --sheet FILE")

    tree = Tree()
    applied, kept, skipped, refused = [], [], [], []
    seen_new, seen_key = {}, {}
    for it in items:
        tag = f"{pathlib.Path(it['sheet']).name}:{it['line']}: " if args.sheet else ""
        if it["kind"] == "kept":
            kept.append(it)
            print(f"  {tag}KEPT    {it['old']} ({it['module']} 0x{it['addr']:08x}) waits on: {it['evidence']}")
            continue
        key = (it["module"], it["addr"])
        if it["new"] in seen_new:
            refused.append((it, f"new name also given at {seen_new[it['new']]}"))
            continue
        if it["addr"] is not None and key in seen_key:
            refused.append((it, f"function already renamed at {seen_key[key]}"))
            continue
        if it["addr"] is None and re.search(r"_([0-9a-fA-F]{8})$", it["old"]):
            a = int(it["old"][-8:], 16)
            mods = {r["module"] for c in S.CPUS for r in tree.rows(c) if r["addr"] == a}
            if len(mods) == 1:
                it["addr"], it["module"] = a, mods.pop()
                key = (it["module"], it["addr"])
        if it["addr"] is not None and it["module"]:
            cur = [r["name"] for r in tree.rows(S.cpu_of(it["module"]))
                   if r["module"] == it["module"] and r["addr"] == it["addr"]]
            if it["new"] in cur and it["old"] not in cur:
                touched = tree.finish(it["old"], it["new"], S.cpu_of(it["module"]))
                if not touched:
                    skipped.append(it)
                    print(f"  {tag}SKIP    {it['old']} -> {it['new']} (already applied)")
                    continue
                applied.append(dict(it, kind=it["kind"] + "-callers"))
                rel = ", ".join(str(p.relative_to(S.REPO)).replace("\\", "/") for p in touched)
                print(f"  {tag}CALLERS {it['old']} -> {it['new']} (already the name at "
                      f"{it['module']} 0x{it['addr']:08x}; stale references rewritten)\n          files: {rel}")
                continue
        try:
            module, addr, touched, had_row = tree.rename(it["old"], it["new"], it["module"], it["addr"])
        except Refused as e:
            refused.append((it, str(e)))
            continue
        it["module"], it["addr"] = module, addr
        seen_new[it["new"]] = f"{it.get('sheet', 'arg')}:{it['line']}"
        seen_key[(module, addr)] = seen_new[it["new"]]
        applied.append(it)
        rel = ", ".join(str(p.relative_to(S.REPO)).replace("\\", "/") for p in touched) or "-"
        print(f"  {tag}RENAME  {it['old']} -> {it['new']} ({module} 0x{addr:08x})"
              f"{'' if had_row else ' [no symbols.txt row]'}\n          files: {rel}")
    for it, why in refused:
        tag = f"{pathlib.Path(it['sheet']).name}:{it['line']}: " if args.sheet else ""
        print(f"  {tag}REFUSED {it['old']} -> {it['new']}: {why}")

    for old, new in tree.moves.items():
        print(f"  move {old.relative_to(S.REPO)} -> {new.relative_to(S.REPO)}")
    changed = tree.changed_files()
    print(f"\n{len(applied)} rename(s), {len(kept)} kept, {len(skipped)} already applied, "
          f"{len(refused)} refused; {len(changed)} file(s) touched"
          + ("" if args.apply else " (dry run; --apply to write)"))
    if not args.apply:
        return 1 if refused else 0
    if refused and args.sheet:
        print("refusing to apply a sheet with refused lines; fix or drop them first")
        return 1
    if not applied and not kept:
        return 1 if refused else 0
    tree.commit()
    append_ledger(applied + kept)
    print(f"written; ledger: {LEDGER.relative_to(S.REPO)} (+{len(applied) + len(kept)} line(s))")
    if args.no_verify:
        return 1 if refused else 0
    if not reverify(changed):
        print("\nBYTES CHANGED after rename: a touched file no longer verifies. "
              "A rename must not change bytes; undo with git and look at the failing file.")
        return 1
    return 1 if refused else 0


if __name__ == "__main__":
    sys.path.insert(0, str(S.REPO / "tools"))
    raise SystemExit(main())
