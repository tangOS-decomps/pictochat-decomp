"""PR-scoped compile+verify: for each src file a PR adds/modifies, find the
functions it defines, look each one up by name in its CPU's symbols.txt
(tools/symnames.py file_functions: the row gives module and address), compile
the committed source with the canonical mwccarm version, and byte-compare
(relocation slots wildcarded) against the extracted binary.

WHY THIS EXISTS / WHAT IT DOES NOT DO
--------------------------------------
Ported from sm64ds-decomp's tools/pr_linkcheck.py, adapted for this repo's
layout: src/ is split by CPU (arm9/arm7) and ARM9 spans four segments (main,
itcm, unk_autoload_0, unk_autoload_2). The CPU comes from the path (src/arm7/
-> arm7, else arm9); a scratch copy elsewhere passes cpu= to check_file.

The byte compare wildcards relocation slots, so on its own it cannot see a call
to the wrong callee or a load of the wrong global. Every byte-identical function
is therefore also run through tools/reloccheck.py, which decodes what the ROM
holds at each relocation slot and compares it with the address the referenced
symbol names (src definitions, symbols.txt, address-suffixed names, local data
content). WRONG-TARGET fails the file; UNRESOLVED (a slot nothing could resolve)
is shown as a warning in the detail column and does not fail.

Every function a file defines that has a symbols.txt row is checked, not only
the first. A non-static definition with no row (a typo, a rename that missed the
row, a file in the wrong CPU dir) is reported UNRESOLVED; a static or inline
helper with no row is the compiler's to inline and is not reported.

Two checks the bytes cannot see run on every file too: tools/check_decls.py
(hand-typed declarations, verdict DECLS) and one more compile with
-requireprotos, output discarded (a call to a function with no declaration in
scope, verdict NOPROTO). The matching flags themselves are not changed.

Usage:
  python tools/pr_linkcheck.py                          # local branch vs origin/main
  python tools/pr_linkcheck.py --base main               # vs a different base ref
  python tools/pr_linkcheck.py --pr 12                    # a GitHub PR (needs gh)
  python tools/pr_linkcheck.py --files src/arm9/a.c src/arm7/b.cpp
  python tools/pr_linkcheck.py --json out.json --md out.md --fail   # CI mode
"""
import argparse
import glob
import io
import json
import pathlib
import re
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
import match as M  # noqa: E402
import reloccheck as RC  # noqa: E402
import symnames as S  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402

_SYM_LINE_RE = re.compile(
    r"^name=(\S+)\s+module=(\S+)\s+addr=0x([0-9a-fA-F]+)\s+size=0x([0-9a-fA-F]+)")


def build_addr_index():
    """{(module, addr)} of every function in config/*/symbols.txt."""
    out = set()
    for sf in glob.glob(str(REPO / "config" / "*" / "symbols.txt")):
        for line in open(sf, encoding="utf-8"):
            m = _SYM_LINE_RE.match(line.strip())
            if m:
                out.add((m.group(2), int(m.group(3), 16)))
    return out


def build_symbol_index():
    """symbol name -> [(addr, size, module), ...] from every generated symbols.txt.

    These are Ghidra-derived boundaries (tools/gen_symbols.py), not a matching
    ledger -- every changed file's declared symbol must appear here or its size
    (needed for the byte-compare) can't be resolved."""
    idx = {}
    for sf in glob.glob(str(REPO / "config" / "*" / "symbols.txt")):
        for line in open(sf, encoding="utf-8"):
            m = _SYM_LINE_RE.match(line.strip())
            if m:
                name, module, addr, size = m.groups()
                idx.setdefault(name, []).append((int(addr, 16), int(size, 16), module))
    return idx


def changed_src_files(args):
    if args.files:
        paths = args.files
    elif args.pr:
        out = subprocess.run(
            ["gh", "pr", "view", str(args.pr), "--json", "files",
             "-q", ".files[].path"],
            cwd=REPO, capture_output=True, text=True, check=True).stdout
        paths = out.splitlines()
    else:
        out = subprocess.run(
            ["git", "diff", "--name-only", "--diff-filter=AM", f"{args.base}...HEAD"],
            cwd=REPO, capture_output=True, text=True, check=True).stdout
        paths = out.splitlines()
    keep = []
    for p in paths:
        p = p.strip()
        # an explicit --files list may name a scratch copy outside src/
        if (p.startswith("src/") or args.files) and (p.endswith(".c") or p.endswith(".cpp")):
            keep.append(p)
    return keep


def emitted_func_symbols(obj: bytes):
    """Every STT_FUNC symbol name a compiled object defines. Needed because this
    repo's symbols.txt can name a C++ method by its address (`FUN_02320728`), not
    the mangled symbol a class method actually links as -- unlike sm64ds-decomp,
    where "the filename IS the mangled symbol". So a lookup by row name can miss even
    though the file compiled a real, matching function under its true name."""
    elf = ELFFile(io.BytesIO(obj))
    symtab = elf.get_section_by_name(".symtab")
    if symtab is None:
        return []
    return [s.name for s in symtab.iter_symbols()
            if s["st_info"]["type"] == "STT_FUNC" and s.name
            and not s.name.startswith("$")  # ARM/Thumb mapping symbols ($t/$a/$d), not real functions
            and s["st_size"] > 0]


def resolve_flags(cfile: pathlib.Path, src_text: str, module: str) -> list[str]:
    """Mirrors match.py main()'s flag selection: module picks the base ARM7/ARM9
    set, then //cpp switches the language and a `// flags: ` line or bare `asm`
    keyword can override -thumb, same as a human running match.py by hand would.

    Returns a LIST to try, not one string: match.py's own docstring says "not
    every function will be Thumb (some hot paths may be -noThumb) - override
    per-function ... if a candidate ... comes out the wrong size", but plenty of
    already-matched files here predate the `// flags: ` convention and carry no
    such override. Rather than only ever guess Thumb and call anything else a
    failure, try the no-Thumb variant too when nothing pins it explicitly."""
    flags = M.DEFAULT_FLAGS_ARM7 if module == "arm7" else M.DEFAULT_FLAGS
    if src_text.startswith("//cpp") and "-lang c99" in flags:
        flags = flags.replace("-lang c99", "-lang c++")
    if "// flags: " in src_text:
        # Delegate to match.py's apply_flags_marker() instead of reimplementing
        # it. The old local copy treated the marker as EITHER an opt-level
        # override OR a -noThumb strip, so a marker carrying BOTH (e.g.
        # `// flags: -O4,s -noThumb`, which FUN_022d5a64 needs) silently kept
        # the default -O4,p and reported a real match as NO-REPRO.
        # apply_flags_marker applies every token structurally - notably it
        # REPLACES the base -O token rather than appending a second one, which
        # mwccarm mis-handles (see notes/tooling.md).
        return [M.apply_flags_marker(flags, src_text, allow_thumb_heuristic=False)]
    if re.search(r"\basm\b", src_text) and "-thumb" in flags:
        # match.py's own heuristic here is a preference, not a certainty: at
        # least one real file (FUN_02332d10, a bare SWI trampoline) documents
        # that the literal word "asm" triggers this strip but the function
        # actually needs -thumb KEPT. Try the heuristic's guess first, then
        # the opposite, instead of failing outright when it guesses wrong.
        return [flags.replace(" -thumb", ""), flags]
    if " -thumb" in flags:
        return [flags, flags.replace(" -thumb", "")]
    return [flags]


_NOPROTO_RE = re.compile(r"^(.*?):(\d+): function has no prototype", re.MULTILINE)


def noproto_errors(path: str, cpu: str | None = None) -> list[tuple[int, str]]:
    """Calls to functions with no declaration in scope: [(line, message), ...].

    mwccarm under -lang c99 accepts an implicit declaration silently, so a file can
    drop a prototype, call the function anyway, and still compile to the same bytes;
    neither the byte compare nor check_decls notices. This compiles the file once
    more with -requireprotos, which turns such a call into the error "function has no
    prototype". The object is thrown away: only the diagnostics matter, and the
    matching flags themselves are not changed. A definition without a prior
    prototype only warns under this flag, so it is not reported."""
    cfile = REPO / path
    try:
        src_text = cfile.read_text(encoding="utf-8")
    except OSError:
        return []
    mks = RC.markers(cfile, src_text, cpu)
    module = mks[0][0] if mks else ("arm7" if (cpu or S.cpu_of_path(cfile)) == "arm7" else "main")
    flags = resolve_flags(cfile, src_text, module)[0] + " -requireprotos"
    version = next((v for v in M.PINNED if (M.MW / v / "mwccarm.exe").is_file()), None)
    if version is None:
        return []
    import os
    import tempfile
    launcher = os.environ.get("MWCCARM_LAUNCHER", "").split()
    with tempfile.TemporaryDirectory() as td:
        cmd = [*launcher, str(M.MW / version / "mwccarm.exe"), *flags.split(),
               "-c", str(cfile), "-o", str(pathlib.Path(td) / "out.o")]
        env = dict(os.environ, LM_LICENSE_FILE=str(M.LICENSE))
        try:
            r = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=90)
        except subprocess.TimeoutExpired:
            return [(0, "-requireprotos compile timed out; not checked")]
    return [(int(m.group(2)), "function has no prototype (call with no declaration in scope)")
            for m in _NOPROTO_RE.finditer(r.stdout + "\n" + r.stderr)]


_ADDRS = None
_RINDEX = None


def check_file(path: str, idx: dict, cpu: str | None = None):
    """One report per function the file defines that has a row in its CPU's
    symbols.txt, plus one UNRESOLVED report per non-static definition with no row.
    `cpu` overrides the path rule (src/arm7/ -> arm7, else arm9) for a scratch copy."""
    cfile = REPO / path
    try:
        src_text = cfile.read_text(encoding="utf-8")
    except OSError as e:
        return [{"file": path, "symbol": None, "verdict": "UNRESOLVED",
                 "detail": f"cannot read file: {e}"}]
    cpu = cpu or S.cpu_of_path(cfile)
    mks = RC.markers(cfile, src_text, cpu)
    stray = [{"file": path, "symbol": name, "verdict": "UNRESOLVED",
              "detail": f"line {line}: '{name}' is defined here but has no row in "
                        f"config/{cpu}/symbols.txt (typo, wrong CPU dir, or a rename that "
                        f"missed the row: tools/rename.py)"}
             for name, line, local in S.unmapped_definitions(cfile, src_text, cpu) if not local]
    if not mks:
        return stray or [{"file": path, "symbol": None, "verdict": "UNRESOLVED",
                          "detail": f"defines no function with a row in config/{cpu}/symbols.txt"}]
    cache = {}
    return [check_marker(path, cfile, src_text, module, addr, name, idx, cache)
            for module, addr, name in mks] + stray


def check_marker(path, cfile, src_text, module, addr, name, idx, cache):
    global _ADDRS, _RINDEX
    if _ADDRS is None:
        _ADDRS = build_addr_index()

    if S.is_nonmatching(src_text):
        # Parked by tools/nonmatching.py: a logic-correct decompilation that is
        # deliberately NOT byte-exact. tools/progress.py counts these
        # separately; failing a PR because one does not reproduce would just be
        # re-reporting what the file already declares about itself.
        return {"file": path, "symbol": name, "verdict": "PARKED",
                "detail": "parked `// NONMATCHING:` - not expected to reproduce byte-for-byte"}

    if name not in idx and (module, addr) not in _ADDRS:
        # Not fatal -- Ghidra's boundary table isn't the size source of truth
        # (see below), just a sanity check that this isn't a typo'd/hallucinated
        # symbol name with no basis in the analysis at all.
        return {"file": path, "symbol": name, "verdict": "UNRESOLVED",
                "detail": f"'{name}' not in config/*/symbols.txt (regenerate with tools/gen_symbols.py?)"}

    flags_variants = resolve_flags(cfile, src_text, module)

    # Sweep mwccarm versions rather than trust a single M.CANONICAL: unlike
    # sm64ds-decomp (whose canonical pin is proven across 100+ functions), this
    # repo's own match.py says its CANONICAL is "still just a starting guess -
    # not yet verified by any real match". Different already-matched functions
    # here may have been confirmed under different dsi/ builds, so a fixed
    # version under-checks real PRs. Same versions match.py --trio sweeps.
    # Crossed with every flags variant (see resolve_flags -- typically just
    # Thumb-vs-ARM) since files predating `// flags: ` carry no explicit pin.
    best = None  # (ndiff, version, flags, resolved_name, code, relocs, target, ok, detail_extra)
    any_compiled = False
    found = False
    for flags in flags_variants:
        if found:
            break
        for version in M.PINNED:
            if (version, flags) not in cache:
                cache[(version, flags)] = M.compile_c(cfile, version, flags)
            obj = cache[(version, flags)]
            if obj is None:
                continue
            any_compiled = True

            code, relocs, _reloc_info = M.extract_func(obj, name)
            if code is None:
                # The row name is descriptive (address-based), not
                # necessarily the real link symbol -- true for every C++ class
                # method in this repo's convention. Try every function the
                # object actually emits and see which byte-matches at the addr.
                for cand_name in emitted_func_symbols(obj):
                    if cand_name == name:
                        continue
                    cand_code, cand_relocs, _ = M.extract_func(obj, cand_name)
                    if cand_code is None:
                        continue
                    try:
                        cand_target = M.target_bytes(module, addr, len(cand_code))
                    except SystemExit:
                        continue
                    ok, ndiff = M.compare(cand_target, cand_code, cand_relocs, verbose=False)
                    extra = f"symbols.txt names '{name}' but the object links as '{cand_name}'"
                    if best is None or ndiff < best[0]:
                        best = (ndiff, version, flags, cand_name, cand_code, cand_relocs, cand_target, ok, extra, obj)
                    if ok:
                        found = True
                        break
                if found:
                    break
                continue

            try:
                target = M.target_bytes(module, addr, len(code))
            except SystemExit as e:
                return {"file": path, "symbol": name, "verdict": "UNRESOLVED", "detail": str(e)}
            ok, ndiff = M.compare(target, code, relocs, verbose=False)
            if best is None or ndiff < best[0]:
                best = (ndiff, version, flags, name, code, relocs, target, ok, "", obj)
            if ok:
                found = True
                break

    if not any_compiled:
        # Distinguish "this box has no compiler to try" from "the file is bad".
        # M.compile_c() returns None for both, and reporting a toolchain gap as
        # COMPILE-FAIL blames the PR for an infrastructure problem. This is not
        # hypothetical: when the project pin moved from dsi/* to 2.0/* the
        # validator box still only had the dsi/* set installed, and every PR
        # touching a src file was told its C "failed to compile".
        missing = [v for v in M.PINNED if not (M.MW / v / "mwccarm.exe").is_file()]
        if len(missing) == len(M.PINNED):
            # FAILING on purpose. This case means nothing was verified, and a
            # green check that verified nothing is worse than a red one: it
            # invites merging an unverified match on false confidence. Keep the
            # cause explicit (it is the box, not the PR) but do not pass.
            return {"file": path, "symbol": name, "verdict": "NO-TOOLCHAIN",
                    "detail": ("cannot validate: NONE of the pinned mwccarm versions are "
                                f"installed on this machine ({', '.join(M.PINNED)}). This is a "
                                "build-box provisioning gap, not a problem with this file - "
                                "install the pinned toolchain (see notes/setup-mwccarm.md).")}
        return {"file": path, "symbol": name, "verdict": "COMPILE-FAIL",
                "detail": ("mwccarm failed to compile this file under every swept version "
                            f"({', '.join(v for v in M.PINNED if v not in missing)})"
                            + (f"; not installed here: {', '.join(missing)}" if missing else ""))}
    if best is None:
        return {"file": path, "symbol": name, "verdict": "COMPILE-FAIL",
                "detail": "compiled, but no emitted symbol matched the function name or the target address"}

    ndiff, version, flags, resolved_name, code, relocs, target, ok, extra, obj = best
    verdict = "VERIFIED" if ok else "NO-REPRO"
    detail_bits = [extra] if extra else []
    reloc = None
    if not ok:
        detail_bits.append(f"{ndiff} word(s) differ from the extracted binary (closest: {version}, `{flags}`)")
    else:
        # Bytes matched with reloc slots wildcarded: now check where they point.
        if _RINDEX is None:
            _RINDEX = RC.Index()
        elf = ELFFile(io.BytesIO(obj))
        fsym = next((f for f in RC.obj_functions(elf) if f[0] == resolved_name), None)
        if fsym is not None:
            rv = RC.check_function(elf, fsym, module, addr, _RINDEX, {resolved_name: addr})
            reloc = rv["verdict"]
            if reloc != "TARGETS-OK":
                detail_bits.append(RC.summary_line(rv))
            if reloc == "WRONG-TARGET":
                verdict = "WRONG-TARGET"
    return {"file": path, "symbol": resolved_name, "verdict": verdict, "reloc": reloc,
            "detail": "; ".join(detail_bits), "addr": f"0x{addr:08x}", "module": module}


_LABEL = {
    "VERIFIED":     "✅ verified (compile + byte-identical; reloc targets checked, warnings in detail)",
    "WRONG-TARGET": "bytes match but a call/branch/pool word points at the wrong address",
    "NO-REPRO":     "❌ near-miss (does NOT reproduce the binary)",
    "COMPILE-FAIL": "❌ compile failed",
    "UNRESOLVED":   "🔶 unresolved (no function with a symbols.txt row)",
    "PARKED":       "⏸️ parked NONMATCHING (logic-correct, not byte-exact by declaration)",
    "NO-TOOLCHAIN": "❌ could not validate (no pinned mwccarm on the build box)",
    "DECLS":        "❌ declaration rule broken (tools/check_decls.py)",
    "NOPROTO":      "❌ calls a function with no declaration in scope (-requireprotos)",
}
_FAIL = {"NO-REPRO", "COMPILE-FAIL", "NO-TOOLCHAIN", "WRONG-TARGET", "DECLS", "NOPROTO"}


def render_md(reports, bad):
    n = len(reports)
    out = []
    if bad:
        kinds = ", ".join(sorted({r["verdict"] for r in reports if r["verdict"] in _FAIL}))
        if all(r["verdict"] == "NO-TOOLCHAIN" for r in reports):
            out.append(f"**Nothing was verified: this build box has no pinned mwccarm "
                        f"installed, so all {n} changed file(s) went unchecked.** "
                        "This is an infrastructure problem, not a problem with the PR.")
        else:
            out.append(f"**{len(bad)} of {n} changed file(s) do not compile/match** ({kinds}).")
    else:
        n_ver = sum(1 for r in reports if r["verdict"] == "VERIFIED")
        n_park = sum(1 for r in reports if r["verdict"] == "PARKED")
        n_unres = sum(1 for r in reports if r["verdict"] == "UNRESOLVED")
        bits = [f"{n_ver} verified byte-for-byte"]
        if n_park:
            bits.append(f"{n_park} parked NONMATCHING (not expected to reproduce)")
        if n_unres:
            bits.append(f"{n_unres} unresolved")
        out.append(f"**{n} changed file(s): " + ", ".join(bits) + ".**")
    out.append("")
    out.append("_Relocation targets are checked by tools/reloccheck.py: WRONG-TARGET "
                "fails, UNRESOLVED slots are listed as warnings in the detail column._")
    out += ["", "| File | Symbol | Result | Detail |", "|---|---|---|---|"]
    for r in reports:
        out.append(f"| `{r['file']}` | `{r['symbol'] or '?'}` | "
                    f"{_LABEL.get(r['verdict'], r['verdict'])} | {r['detail']} |")
    return "\n".join(out) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main", help="base ref for git diff")
    ap.add_argument("--pr", type=int, default=None, help="GitHub PR number (uses gh)")
    ap.add_argument("--files", nargs="*", help="explicit file list instead of a diff")
    ap.add_argument("--json", default=None)
    ap.add_argument("--md", default=None, help="write a markdown report (for PR comments)")
    ap.add_argument("--fail", action="store_true",
                    help="exit 1 if any file fails to compile or match")
    args = ap.parse_args()

    idx = build_symbol_index()
    files = changed_src_files(args)
    if not files:
        print("no changed src/*.c|*.cpp files to check")
        return

    print(f"link-checking {len(files)} changed src file(s) ...\n")
    reports, bad = [], []
    for path in files:
        for rep in check_file(path, idx):
            reports.append(rep)
            mark = {"VERIFIED": "ok     ", "NO-REPRO": "NOREPRO", "COMPILE-FAIL": "FAIL   ",
                    "UNRESOLVED": "?      ", "WRONG-TARGET": "WRONGTG"}.get(rep["verdict"], rep["verdict"])
            rv = f" [relocs {rep['reloc']}]" if rep.get("reloc") else ""
            print(f"  {mark} {path}  ({rep['symbol'] or '?'}){rv}" + (f" -- {rep['detail']}" if rep['detail'] else ""))
            if rep["verdict"] in _FAIL:
                bad.append((path, rep["verdict"]))

    # Declarations and file type (tools/check_decls.py): a hand-typed SDK prototype or
    # plain C in a .cpp compiles to the same bytes, so the byte check above cannot see it.
    import check_decls  # noqa: E402
    present = [p for p in files if (REPO / p).is_file()]
    for path, line, rule, msg in check_decls.check(present):
        reports.append({"file": path, "symbol": None, "verdict": "DECLS",
                        "detail": f"line {line}: {rule}: {msg}"})
        print(f"  DECLS   {path}:{line}  {rule}: {msg}")
        bad.append((path, "DECLS"))

    # Implicit declarations: a call to a function nothing declares compiles to the same
    # bytes under -lang c99, so the byte check cannot see it either. One extra compile
    # per file with -requireprotos (output discarded) turns those calls into errors.
    n_checked = n_noproto = 0
    for path in present:
        if not path.endswith(".c"):
            continue
        n_checked += 1
        for line, msg in noproto_errors(path):
            n_noproto += 1
            reports.append({"file": path, "symbol": None, "verdict": "NOPROTO",
                            "detail": f"line {line}: {msg}"})
            print(f"  NOPROTO {path}:{line}  {msg}")
            bad.append((path, "NOPROTO"))
    print(f"\n-requireprotos: {n_checked} file(s) compiled, {n_noproto} call(s) with no declaration in scope")

    if args.json:
        pathlib.Path(args.json).write_text(json.dumps(reports, indent=1))
    if args.md:
        pathlib.Path(args.md).write_text(render_md(reports, bad), encoding="utf-8")
    if bad:
        print("\nvalidation FAILED: " + "; ".join(f"{p} [{v}]" for p, v in bad))
        if args.fail:
            sys.exit(1)


if __name__ == "__main__":
    main()
