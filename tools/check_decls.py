"""Catch hand-typed declarations and C/C++ mix-ups before they land.

A matched file used to carry its own copies of the SDK prototypes it called
(OS_DisableInterrupts, MI_CpuCopy8, DC_StoreRange ...), each with whatever types
its author guessed, and plain C sat in .cpp files wrapped in extern "C". Both
compile to the same bytes, which is why the byte gates never noticed, and both
are the first thing a reader of the code notices. This check fails on them:

  REDECL   a top-level prototype of a function some include/**/*.h already
           declares. Include that header instead.
  SDKDECL  a top-level prototype of a NitroSDK/NITRO-System function (OS_, MI_,
           DC_, GX_, SND_, WM_, NNS_ ...) that no header declares yet. Add it to
           the matching include/nitro/<area>/<topic>.h and include that.
  CPP      a .cpp file with nothing C++ in it (no class, namespace, template,
           operator, reference or ::). Plain C goes in a .c file, without //cpp
           and without extern "C".
  EXTERNC  extern "C" in a .c file, or //cpp at the top of a .c file.
  DUPTYPE  a struct, union or typedef a header already defines (a private copy of
           OSAlarm, WMPortSendCallback ...), or a private u8/u16/u32/BOOL typedef.
           Use the header's type; if it is wrong, fix the header. A local view
           that the bytes really need (a volatile copy, say) is allowed when one
           of the three lines above it says `check_decls: allow <why>`.

Game functions without a header yet (Comm_*, FUN_*, ...) may still be declared
where they are used; SDK functions may not.

    python tools/check_decls.py                  # every src file
    python tools/check_decls.py --files a.c b.c  # just these
    python tools/check_decls.py --summary        # counts per rule only

tools/pr_linkcheck.py runs check() on the files a PR touches and fails on any
hit, so this holds for every new match."""
import argparse
import pathlib
import re
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent

SDK_PREFIX = re.compile(
    r"^(OSi?|MIi?|DC|IC|SVC|GXi?|GXS|G2S?|G3|PXIi?|SNDi?|WMi?|WMSP|FSi?|CARDi?|CTRDGi?|PMi?|TP|"
    r"RTCi?|CP|FX|MATH|SPI|NNSi?_[A-Za-z]+)_")
# One C declaration ending in `);` - return type, name, parameter list.
DECL = re.compile(r"^\s*(?:extern\s+)?(?:const\s+|unsigned\s+|signed\s+|struct\s+|volatile\s+)*"
                  r"[A-Za-z_]\w*[\s\*]+(?:const\s*\**\s*)?([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*;", re.S)
KEYWORDS = {"void", "int", "char", "short", "long", "unsigned", "signed", "const", "volatile",
            "struct", "union", "enum", "return", "sizeof", "if", "while", "for", "switch"}
CPP_HINT = re.compile(r"::|\bclass\s+\w|\bnamespace\b|\btemplate\s*<|\boperator\b|\bnew\b|\bdelete\b"
                      r"|\b\w+\s*&\s*\w+\s*[,)]|\bthis\b")


def _strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def top_level_decls(text):
    """[(name, line_no)] of function prototypes outside any function body."""
    code = _strip_comments(text)
    out, depth, buf, start = [], 0, "", 1
    line = 1
    for ch in code:
        if ch == "\n":
            line += 1
        if depth == 0:
            if not buf.strip():
                start = line
            buf += ch
        if ch == "{":
            # extern "C" { and namespace X { do not open a body
            if depth == 0 and re.search(r'(extern\s+"C"|namespace\s+\w*)\s*\{$', buf):
                buf = ""
                continue
            depth += 1
            buf = ""
        elif ch == "}":
            depth = max(0, depth - 1)
            buf = ""
        elif ch == ";" and depth == 0:
            stmt = "\n".join(l for l in buf.split("\n") if not l.strip().startswith("#"))
            m = DECL.match(stmt)
            if m and "=" not in stmt and m.group(1) not in KEYWORDS                     and not re.match(r"\s*typedef\b", stmt):
                out.append((m.group(1), start))
            buf = ""
        elif ch == "\n" and depth == 0 and buf.strip().startswith("#"):
            buf = ""
    return out


def header_index():
    """{function name: first header path that declares it}."""
    idx = {}
    for h in sorted((REPO / "include").rglob("*.h")):
        rel = h.relative_to(REPO).as_posix()
        for name, _ in top_level_decls(h.read_text(encoding="utf-8", errors="ignore")):
            idx.setdefault(name, rel)
    return idx


TYPE_DEF = re.compile(r"\}\s*(\w+)\s*;|\btypedef\s+(?:struct|union|enum)\s+(\w+)\s+\w+\s*;"
                      r"|^\s*(?:typedef\s+)?(?:struct|union)\s+(\w+)\s*\{|\btypedef\s+[^;{}()]*?\b(\w+)\s*;", re.M)
BASIC_TYPES = {"u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "vu8", "vu16", "vu32", "vu64",
               "vs8", "vs16", "vs32", "vs64", "BOOL"}


def defined_types(text):
    """{type name: line} for every struct/union/typedef name defined in `text`."""
    code = _strip_comments(text)
    out = {}
    for m in TYPE_DEF.finditer(code):
        name = next(g for g in m.groups() if g)
        out.setdefault(name, code.count("\n", 0, m.start()) + 1)
    return out


_TYPE_IDX = None


def type_index():
    """{type name: first header that defines it}."""
    global _TYPE_IDX
    if _TYPE_IDX is None:
        _TYPE_IDX = {}
        for h in sorted((REPO / "include").rglob("*.h")):
            rel = h.relative_to(REPO).as_posix()
            for name in defined_types(h.read_text(encoding="utf-8", errors="ignore")):
                _TYPE_IDX.setdefault(name, rel)
    return _TYPE_IDX


def check(paths, idx=None):
    """[(path, line, rule, message)] for each file in `paths` (repo-relative or absolute)."""
    idx = header_index() if idx is None else idx
    tidx = type_index()
    hits = []
    for p in paths:
        p = pathlib.Path(p)
        full = p if p.is_absolute() else REPO / p
        rel = full.relative_to(REPO).as_posix()
        text = full.read_text(encoding="utf-8", errors="ignore")
        for name, line in top_level_decls(text):
            if name in idx:
                hits.append((rel, line, "REDECL", f"{name} is declared in {idx[name]}; include it"))
            elif SDK_PREFIX.match(name):
                hits.append((rel, line, "SDKDECL", f"{name} is an SDK function; declare it in include/nitro/"))
        lines = text.split("\n")
        for name, line in defined_types(text).items():
            if any("check_decls: allow" in l for l in lines[max(0, line - 4):line]):
                continue
            if name in BASIC_TYPES:
                hits.append((rel, line, "DUPTYPE", f"private typedef of {name}; include include/nds/types.h"))
            elif name in tidx:
                hits.append((rel, line, "DUPTYPE", f"{name} is defined in {tidx[name]}; use that one"))
        code = _strip_comments(text)
        if full.suffix == ".cpp" and not CPP_HINT.search(code.replace('extern "C"', "")):
            hits.append((rel, 1, "CPP", "nothing C++ in this file; make it a .c"))
        if full.suffix == ".c" and ('extern "C"' in code or text.startswith("//cpp")):
            hits.append((rel, 1, "EXTERNC", 'extern "C" / //cpp in a .c file'))
    return hits


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--files", nargs="*")
    ap.add_argument("--summary", action="store_true")
    args = ap.parse_args()
    files = args.files or sorted(str(p) for d in ("arm9", "arm7")
                                 for p in (REPO / "src" / d).glob("*.c*"))
    hits = check(files)
    if args.summary:
        from collections import Counter
        for rule, n in Counter(h[2] for h in hits).most_common():
            print(f"{rule:8s} {n}")
    else:
        for path, line, rule, msg in hits:
            print(f"{path}:{line}: {rule}: {msg}")
    print(f"{len(hits)} problem(s) in {len({h[0] for h in hits})} of {len(files)} file(s)")
    sys.exit(1 if hits else 0)


if __name__ == "__main__":
    main()
