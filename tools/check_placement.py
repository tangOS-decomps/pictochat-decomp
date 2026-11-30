"""Enforce the src/ layout that the build and the counters actually read.

Everything under src/ lives in exactly two places: src/arm9/ and src/arm7/.
configure.py walks only those two dirs, progress.py globs only those two, and
ledger.py banks only into those two (src_path: module "arm7" -> arm7, every
other module including the autoloads -> arm9). A file anywhere else under src/
is never compiled, never linked, and never counted. Six driver PRs landed flat
src/*.c files on 2026-08-07 (#83 #91 #94 #99 #104 and a sibling of #82) that
byte-verified and went green anyway before a human caught the paths. This gate
makes CI catch them instead.

Checks, in order:

  1. STRUCTURE -- no files directly under src/, no subdirs other than arm7 and
     arm9, no nesting below them. Anything else is invisible to the build.
  2. FUNCTIONS -- every .c/.cpp defines at least one function that has a row in
     its CPU's table (src/arm7/ -> config/arm7/symbols.txt, src/arm9/ ->
     config/arm9/symbols.txt), and no non-static definition lacks a row
     (tools/symnames.py file_functions / unmapped_definitions: the function
     name is the only link from a file to its address). A definition whose name
     is a row in the OTHER CPU's table means the file sits in the wrong dir: it
     compiles with the wrong -proc and can still byte-match by luck on
     Thumb-common encodings, so placement is not cosmetic.
  3. COLLISION -- a .c and a .cpp sharing a stem in the same dir both map to
     build/<cpu>/<stem>.o, which breaks ninja outright (seen on #90).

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


def function_problems(path, cpu):
    """Problems tying one file to its functions in config/<cpu>/symbols.txt."""
    try:
        text = path.read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError) as e:
        return [f"unreadable: {e}"]
    other = "arm9" if cpu == "arm7" else "arm7"
    out = []
    for name, line, local in S.unmapped_definitions(path, text, cpu):
        if name in S.symbol_rows(other):
            out.append(f"line {line}: {name} is an {other} function (config/{other}/symbols.txt) "
                       f"-- wrong dir, wrong -proc; it belongs in src/{other}/")
        elif not local:
            out.append(f"line {line}: {name} has no row in config/{cpu}/symbols.txt -- name the "
                       f"function exactly as its row (a helper the compiler inlines must be static)")
    if not S.file_functions(path, text, cpu) and not out:
        out.append(f"defines no function that has a row in config/{cpu}/symbols.txt")
    return out


def check(src):
    problems = []

    for p in sorted(src.iterdir()):
        if p.is_file():
            problems.append(f"{p.relative_to(src.parent)}: flat file directly under src/ "
                            "-- never compiled or counted; move it into src/arm9/ or "
                            "src/arm7/ by the CPU of the function it defines")
        elif p.is_dir() and p.name not in ALLOWED_DIRS:
            problems.append(f"{p.relative_to(src.parent)}/: unknown dir under src/ "
                            "-- only arm7/ and arm9/ are built")

    for sub in sorted(ALLOWED_DIRS):
        d = src / sub
        if not d.is_dir():
            continue
        stems = {}
        for p in sorted(d.iterdir()):
            rel = p.relative_to(src.parent)
            if p.is_dir():
                problems.append(f"{rel}/: nested dir -- configure.py does not recurse")
                continue
            if p.suffix not in (".c", ".cpp"):
                continue
            stems.setdefault(p.stem, []).append(p.name)
            for msg in function_problems(p, sub):
                problems.append(f"{rel}: {msg}")
        for stem, names in sorted(stems.items()):
            if len(names) > 1:
                problems.append(f"src/{sub}/{{{', '.join(sorted(names))}}}: same stem maps "
                                f"both to build/{sub}/{stem}.o -- ninja cannot build this")

    return problems


def main():
    src = find_src(pathlib.Path.cwd().resolve())
    problems = check(src)
    for p in problems:
        print(p)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
