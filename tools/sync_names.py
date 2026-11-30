"""Check that src/ and config/{arm9,arm7}/symbols.txt agree.

symbols.txt is the original record of every function's name, module, address and
size. A src file is tied to its functions only by the functions it DEFINES: each
definition is looked up by name in its CPU's table (src/arm7/ -> config/arm7,
src/arm9/ -> config/arm9; tools/symnames.py file_functions). So there is nothing
to copy any more (this tool used to copy names from per-file `// decomp:` markers
into the table); what is left is the consistency check:

  * every non-static function a src file defines has a row in its CPU's table
    (a typo, a rename that missed the row, or a file in the wrong CPU dir fails;
    a static/inline helper with no row is one the compiler inlines, and passes);
  * every src file defines at least one function that has a row;
  * no name is defined by two src files of one CPU;
  * no name sits on two rows of one CPU's table.

A new match of FUN_0232abcd just defines FUN_0232abcd (already a row). A rename
edits the row, the definition and the callers together: tools/rename.py.

    python tools/sync_names.py            # list problems
    python tools/sync_names.py --check    # same, exit 1 if there are any (CI)
"""
import argparse
import sys

import symnames as S


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="exit 1 on any problem")
    ap.add_argument("--apply", action="store_true",
                    help="accepted for old scripts; there is nothing to write any more")
    ap.add_argument("-q", "--quiet", action="store_true", help="count only")
    args = ap.parse_args()
    problems = S.consistency_problems()
    if not args.quiet:
        for p in problems:
            print(f"  {p}")
    nfiles = len(S.src_files())
    nfuncs = sum(len(v) for v in S.all_file_functions().values())
    print(f"{len(problems)} problem(s); {nfiles} src file(s) define {nfuncs} function(s) "
          f"with a symbols.txt row")
    if args.apply:
        print("--apply: nothing to write (names live in symbols.txt; rename with tools/rename.py)")
    return 1 if (args.check and problems) else 0


if __name__ == "__main__":
    sys.path.insert(0, str(S.REPO / "tools"))
    raise SystemExit(main())
