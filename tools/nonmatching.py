"""The NONMATCHING hatch: park genuinely-unmatchable functions with
logic-correct C.

A function is NONMATCHING when its C compiles and has the RIGHT logic (the
oracle's word-mismatch count is small and reloc-aware) but cannot be made
byte-exact at this compiler tier - e.g. a base-address materialization
mwccarm folds differently than the ROM, or a similar backend
instruction-selection quirk. This is exactly what pret/pokediamond marks with
`#ifdef NONMATCHING`. It counts toward decompiled-but-not-matched, so the
progress numbers (tools/progress.py) stay honest.

Discipline (ported from sm64ds-decomp's tools/nonmatching.py): a function only
belongs here if it (a) compiles, (b) does NOT byte-match, and (c) is CLOSE
(divergence <= --max-div, default 12) - i.e. the logic is verified right and
only the codegen floor remains. Don't park something you just haven't figured
out yet; that's still a fresh target for tools/templates.py, tools/m2c_draft.py,
or the permuter (see notes/matching-style.md).

  progress/nonmatching.jsonl : local bookkeeping, one line per parked function
  src/<cpu>/...           : the logic-correct C with a // NONMATCHING header, inside
                           the function's whole file (config/file_map.json) when it
                           has one, else src/arm{9,7}/<name>.c(pp). The header parks
                           the next function only.

Usage:
    python tools/nonmatching.py add --c cand.c --func NAME --module unk_autoload_0 \
        --addr 0x02320a64 --size 0x52 --reason "base materialization"
    python tools/nonmatching.py stats
"""
import argparse
import pathlib
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
import match as M    # noqa: E402
import ledger as L   # noqa: E402
import symnames as S  # noqa: E402

HEADER = ("// NONMATCHING: {reason} (div={div}). Logic verified correct vs ROM; not\n"
          "// byte-matchable from C at mwccarm {version} (see notes/matching-style.md).\n"
          "// Counts as decompiled, not matched.\n")


def add(args):
    flags = args.flags or (M.DEFAULT_FLAGS_ARM7 if args.module == "arm7" else M.DEFAULT_FLAGS)
    cfile = pathlib.Path(args.c)
    src_text = cfile.read_text(encoding="utf-8")
    flags = M.apply_flags_marker(flags, src_text, allow_thumb_heuristic=not args.flags)

    target = M.target_bytes(args.module, args.addr, args.size)
    obj = M.compile_c(cfile, args.version, flags)
    if obj is None:
        sys.exit("nonmatching: candidate does not compile - fix it first, this hatch "
                  "is only for logic-correct-but-unmatchable C")
    code, relocs, _ = M.extract_func(obj, args.func)
    if code is None:
        sys.exit(f"nonmatching: symbol '{args.func}' not found in compiled object")
    ok, ndiff = M.compare(target, code, relocs, verbose=False)
    if ok:
        sys.exit("nonmatching: this candidate actually MATCHES - bank it as a real match "
                 "instead (tools/ledger.py), don't park it")
    if ndiff > args.max_div:
        sys.exit(f"nonmatching: {ndiff} word mismatches > --max-div {args.max_div} - "
                 f"this isn't close enough to be a codegen-floor park; keep iterating")

    # No address line: the file is tied to (module, addr) by the function it
    # defines, looked up in config/<cpu>/symbols.txt (tools/symnames.py).
    header = HEADER.format(reason=args.reason, div=ndiff, version=args.version)
    src_text = S.strip_legacy_marker(src_text)
    body = src_text if src_text.endswith("\n") else src_text + "\n"
    if body.startswith("//cpp"):
        first, rest = body.split("\n", 1)
        body = first + "\n" + header + rest
    else:
        body = header + body

    ext = "cpp" if body.startswith("//cpp") else "c"
    if L.key_of({"module": args.module, "addr": args.addr}) in L.load_done():
        sys.exit("nonmatching: already matched or parked at this (module, addr)")
    mapped = L.mapped_src_path(args.module, args.func)
    if mapped is not None:
        # A mapped function is parked inside its whole file (config/file_map.json),
        # at its ROM position; the NONMATCHING header parks it and only it.
        import tempfile
        import merge_files as MF
        with tempfile.TemporaryDirectory() as td:
            tmp = pathlib.Path(td) / "src" / S.cpu_of(args.module) / f"{args.func}.{ext}"
            tmp.parent.mkdir(parents=True)
            tmp.write_text(body, encoding="utf-8")
            try:
                MF.add_file(tmp, MF.Index(), S.cpu_of(args.module), stage=False)
            except MF.Refused as e:
                sys.exit(f"nonmatching: could not park it in {mapped.relative_to(REPO)}: {e}")
        out = mapped
    else:
        out = L.src_path(args.module, args.func, ext)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(body, encoding="utf-8")
    st = L.append_nonmatching({"addr": args.addr, "name": args.func, "size": args.size,
                                "module": args.module, "divergences": ndiff,
                                "reason": args.reason})
    if not st:
        sys.exit("nonmatching: already matched or parked at this (module, addr)")
    print(f"parked {args.func} @ 0x{args.addr:08x} ({ndiff} word mismatch(es)) -> "
          f"{out.relative_to(REPO)}")


def stats(args):
    n = sum(1 for _ in L.read_records(L.NONMATCHING))
    print(f"{n} function(s) parked in progress/nonmatching.jsonl")
    by_reason = {}
    for r in L.read_records(L.NONMATCHING):
        by_reason[r.get("reason", "?")] = by_reason.get(r.get("reason", "?"), 0) + 1
    for reason, count in sorted(by_reason.items(), key=lambda kv: -kv[1]):
        print(f"  {count:4}  {reason}")


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)

    a = sub.add_parser("add")
    a.add_argument("--c", required=True)
    a.add_argument("--func", required=True)
    a.add_argument("--module", default="unk_autoload_0", choices=list(M.MODULES))
    a.add_argument("--addr", type=lambda x: int(x, 0), required=True)
    a.add_argument("--size", type=lambda x: int(x, 0), required=True)
    a.add_argument("--reason", required=True)
    a.add_argument("--max-div", type=int, default=12)
    a.add_argument("--version", default=M.CANONICAL)
    a.add_argument("--flags", default=None)
    a.set_defaults(handler=add)

    s = sub.add_parser("stats")
    s.set_defaults(handler=stats)

    args = ap.parse_args()
    args.handler(args)


if __name__ == "__main__":
    main()
