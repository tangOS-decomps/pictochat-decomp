"""Enforce the src/ layout that the build and the counters actually read.

Everything under src/ lives below exactly two top folders, src/arm9/ and src/arm7/;
the top folder is the CPU (tools/symnames.py cpu_of_path: src/arm7/wl/wl_mac.c is
arm7). configure.py, progress.py and chaos_db_ci.py walk both trees recursively. A
file anywhere else under src/ is never compiled, never linked and never counted. Six
driver PRs landed flat src/*.c files on 2026-08-07 (#83 #91 #94 #99 #104 and a
sibling of #82) that byte-verified and went green anyway before a human caught the
paths. This gate makes CI catch them instead.

Where a file may sit (config/file_map.json, the map of original source files):

  * at the path the map gives it: src/<cpu>/<area>/<file>.c, a whole original
    source file holding its members in ROM order;
  * or directly in src/<cpu>/ as a one-function file (the layout before files were
    merged), but only while the function's mapped file does not exist yet. Once it
    does, a new match goes into it (tools/merge_files.py --add, which ledger.bank
    and land.py use).

Checks, in order:

  1. STRUCTURE -- no files directly under src/, no top folders other than arm7 and
     arm9, and no file in a subfolder unless config/file_map.json names that path.
  2. FUNCTIONS -- every .c/.cpp defines at least one function that has a row in
     its CPU's table (config/<cpu>/symbols.txt), and no non-static definition lacks
     a row (tools/symnames.py file_functions / unmapped_definitions: the function
     name is the only link from a file to its address). A definition whose name is
     a row in the OTHER CPU's table means the file sits under the wrong top folder:
     it compiles with the wrong -proc and can still byte-match by luck on
     Thumb-common encodings, so placement is not cosmetic.
  3. MAP -- a file at a mapped path defines only that entry's members; a function
     in another entry's file fails with the path the map gives it. A one-function
     file whose function's mapped file already exists fails the same way. The map
     itself: every entry sits under src/<its cpu>/ and names only functions that
     have a row (a rename that missed the map shows up here).
  4. STEMS -- file stems are unique per CPU across all folders (build/<cpu>/...
     object names and the ninja graph stay unambiguous; a .c and a .cpp sharing a
     stem broke ninja on #90).

Exit 0 with no output on a clean tree; exit 1 listing every violation. Run from
the repo root (CI) or anywhere inside the repo (it walks up to find src/).
"""
import pathlib
import sys

import symnames as S

ALLOWED_DIRS = {"arm7", "arm9"}


def find_src(start):
    for d in [start] + list(start.parents):
        if (d / "src").is_dir() and (d / "configure.py").is_file():
            return d / "src"
    sys.exit("check_placement: no repo root (src/ + configure.py) above " + str(start))


def function_problems(path, cpu, text=None):
    """Problems tying one file to its functions in config/<cpu>/symbols.txt."""
    if text is None:
        try:
            text = path.read_text(encoding="utf-8")
        except (OSError, UnicodeDecodeError) as e:
            return [f"unreadable: {e}"]
    other = "arm9" if cpu == "arm7" else "arm7"
    out = []
    for name, line, local in S.unmapped_definitions(path, text, cpu):
        if name in S.symbol_rows(other):
            out.append(f"line {line}: {name} is an {other} function (config/{other}/symbols.txt) "
                       f"-- wrong top folder, wrong -proc; it belongs under src/{other}/")
        elif not local:
            out.append(f"line {line}: {name} has no row in config/{cpu}/symbols.txt -- name the "
                       f"function exactly as its row (a helper the compiler inlines must be static)")
    if not S.file_functions(path, text, cpu) and not out:
        out.append(f"defines no function that has a row in config/{cpu}/symbols.txt")
    return out


def map_problems(rel, cpu, flat, fns, root):
    """MAP check for one file: `fns` = [(name, ...)] it defines with rows."""
    out = []
    entry = S.entry_for_path(rel)
    for f in fns:
        name = f[0]
        want = S.mapped_path(cpu, name)
        if want is None or want == rel:
            continue
        if entry is not None:
            out.append(f"{name} does not belong in this file: config/file_map.json puts it in {want}")
        elif flat and (root / want).is_file():
            out.append(f"{name} belongs in {want} (config/file_map.json), which exists: add it "
                       f"there with tools/merge_files.py --add, not as a one-function file")
    return out


def map_self_problems():
    out = []
    stems = {}
    for e in S.map_entries():
        path, cpu = e.get("path", ""), e.get("cpu")
        if not path.startswith(f"src/{cpu}/") or not path.endswith((".c", ".cpp")):
            out.append(f"config/file_map.json: {path}: not a .c/.cpp under src/{cpu}/")
        rows = S.symbol_rows(cpu)
        for name in S.map_members(e):
            if name not in rows:
                out.append(f"config/file_map.json: {path}: {name} has no row in "
                           f"config/{cpu}/symbols.txt (renamed without tools/rename.py?)")
        stem = pathlib.PurePosixPath(path).stem
        if (cpu, stem) in stems:
            out.append(f"config/file_map.json: {path} and {stems[(cpu, stem)]} share the stem {stem}")
        stems[(cpu, stem)] = path
    return out


def check(src):
    problems = []
    root = src.parent

    for p in sorted(src.iterdir()):
        if p.is_file():
            problems.append(f"{p.relative_to(root)}: flat file directly under src/ "
                            "-- never compiled or counted; move it into src/arm9/ or "
                            "src/arm7/ by the CPU of the function it defines")
        elif p.is_dir() and p.name not in ALLOWED_DIRS:
            problems.append(f"{p.relative_to(root)}/: unknown dir under src/ "
                            "-- only arm7/ and arm9/ are built")

    problems += map_self_problems()

    for sub in sorted(ALLOWED_DIRS):
        d = src / sub
        if not d.is_dir():
            continue
        stems = {}
        for p in sorted(q for q in d.rglob("*") if q.is_file()):
            if p.suffix not in (".c", ".cpp"):
                continue
            rel = p.relative_to(root).as_posix()
            flat = p.parent == d
            stems.setdefault(p.stem, []).append(rel)
            if not flat and S.entry_for_path(rel) is None:
                problems.append(f"{rel}: not a path in config/file_map.json -- a file below "
                                f"src/{sub}/<area>/ must be one of the map's files (add the entry "
                                f"with its evidence, or keep a one-function file directly in src/{sub}/)")
            try:
                text = p.read_text(encoding="utf-8")
            except (OSError, UnicodeDecodeError) as e:
                problems.append(f"{rel}: unreadable: {e}")
                continue
            for msg in function_problems(p, sub, text):
                problems.append(f"{rel}: {msg}")
            fns = S.file_functions(p, text, sub)
            if flat and len(fns) > 1:
                problems.append(f"{rel}: defines {len(fns)} functions directly in src/{sub}/ -- "
                                f"a file there holds one function; put them in their mapped "
                                f"file(s) with tools/merge_files.py --add")
            for msg in map_problems(rel, sub, flat, fns, root):
                problems.append(f"{rel}: {msg}")
        for stem, paths in sorted(stems.items()):
            if len(paths) > 1:
                problems.append(f"{{{', '.join(sorted(paths))}}}: same stem {stem} twice under "
                                f"src/{sub}/ -- file stems must be unique per CPU")

    return problems


def main():
    src = find_src(pathlib.Path.cwd().resolve())
    problems = check(src)
    for p in problems:
        print(p)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
