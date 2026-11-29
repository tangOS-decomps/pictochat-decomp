"""Copy function names from the `// decomp:` markers in src/ into
config/{arm9,arm7}/symbols.txt, joined by module + addr.

symbols.txt comes from the Ghidra export (tools/gen_symbols.py) and so starts out
with placeholder names only; the real names live in the src markers. This makes the
symbol table carry them, so the named bar (tools/progress.py) and every tool that
reads symbols.txt see the names. gen_symbols.py keeps non-placeholder names on
regeneration, so a sync survives a re-export.

Rules: a marker name replaces the row name unless the marker is itself a placeholder
and the row already has a real name (never downgrade). Two markers giving different
names for one module+addr are a conflict: reported, row left alone. A marker with no
row is reported (the table is Ghidra's boundary list; add the row there).

    python tools/sync_names.py            # dry run: list what would change
    python tools/sync_names.py --apply    # write symbols.txt
    python tools/sync_names.py --check    # exit 1 if a write is pending (CI)
"""
import argparse
import sys

import symnames as S


def plan():
    """(changes, conflicts, orphans). changes: [(cpu, row, new_name)]."""
    by_key = {}
    for path, module, addr, name in S.src_markers():
        by_key.setdefault((module, addr), {}).setdefault(name, []).append(path)
    changes, conflicts, orphans = [], [], []
    for cpu in S.CPUS:
        _, rows = S.read_symbols(cpu)
        have = {(r["module"], r["addr"]): r for r in rows}
        for (module, addr), names in sorted(by_key.items()):
            if S.cpu_of(module) != cpu:
                continue
            row = have.get((module, addr))
            real = [n for n in names if not S.is_placeholder(n)]
            if row is None:
                orphans.append((module, addr, sorted(names)))
                continue
            if len(set(real)) > 1:
                conflicts.append((module, addr, {n: [str(p.relative_to(S.REPO)) for p in names[n]] for n in real}))
                continue
            new = real[0] if real else next(iter(names))
            if new == row["name"]:
                continue
            if S.is_placeholder(new) and not S.is_placeholder(row["name"]):
                continue
            changes.append((cpu, row, new))
    return changes, conflicts, orphans


def apply(changes):
    for cpu in S.CPUS:
        mine = [(r, n) for c, r, n in changes if c == cpu]
        if not mine:
            continue
        lines, _ = S.read_symbols(cpu)
        for r, n in mine:
            lines[r["i"]] = S.format_row(n, r["module"], r["addr"], r["size"])
        S.write_symbols(cpu, lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("-q", "--quiet", action="store_true", help="counts only")
    args = ap.parse_args()
    changes, conflicts, orphans = plan()
    if not args.quiet:
        for cpu, r, n in changes:
            print(f"  {cpu} {r['module']} 0x{r['addr']:08x}  {r['name']} -> {n}")
    for module, addr, d in conflicts:
        print(f"  CONFLICT {module} 0x{addr:08x}: " + "; ".join(f"{n} in {', '.join(ps)}" for n, ps in d.items()))
    for module, addr, names in orphans:
        print(f"  NO-ROW {module} 0x{addr:08x} {' '.join(names)} (not in symbols.txt)")
    print(f"{len(changes)} rename(s), {len(conflicts)} conflict(s), {len(orphans)} marker(s) without a row")
    if args.apply and changes:
        apply(changes)
        print("symbols.txt written")
    elif changes and not args.apply:
        print("dry run; --apply to write")
    if args.check and changes:
        return 1
    return 0


if __name__ == "__main__":
    sys.path.insert(0, str(S.REPO / "tools"))
    raise SystemExit(main())
