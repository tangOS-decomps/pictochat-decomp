"""Catch hand-typed declarations and C/C++ mix-ups before they land.

A matched file used to carry its own copies of the SDK prototypes it called
(OS_DisableInterrupts, MI_CpuCopy8, DC_StoreRange ...), each with whatever types
its author guessed, and plain C sat in .cpp files wrapped in extern "C". Both
compile to the same bytes, which is why the byte gates never noticed, and both
are the first thing a reader of the code notices. This check fails on them:

  REDECL   a prototype of a function some include/**/*.h already declares
           (top level, static or inside a function body). Include that header.
  SDKDECL  a prototype of a NitroSDK/NITRO-System function (OS_, MI_, DC_, GX_,
           SND_, WM_, PAD_, TPi_, EXIi_, INITi_, NNS_ ...) that no header declares yet. Add it to the
           matching include/nitro/<area>/<topic>.h and include that.
  EXTDATA  an `extern` of a global some header already declares. Include the
           header and use its type; a local extern with a different type is a
           private view of shared data.
  NOHDR    a file defines a function (one with a symbols.txt row) that a
           header declares, but does not include that header, so nothing checks
           that the definition and the declaration agree.
  CPP      a .cpp file with nothing C++ in it (no class, namespace, template,
           operator, reference or ::). Plain C goes in a .c file, without //cpp
           and without extern "C".
  EXTERNC  extern "C" in a .c file, or //cpp at the top of a .c file.
  DUPTYPE  a struct, union or typedef a header already defines (a private copy of
           OSAlarm, WMPortSendCallback ...), or a private u8/u16/u32/BOOL typedef
           outside include/nds/types.h. Use the header's type; if it is wrong,
           fix the header.

A declaration the bytes really need (a volatile view of a shared table, say) is
allowed when one of the three lines above it says `check_decls: allow <why>`.

Game functions without a header yet (Comm_*, FUN_*, ...) may still be declared
where they are used; SDK functions may not. Headers are checked too: a header
that re-declares something another header already declares is a hit.

    python tools/check_decls.py                  # every src file and header
    python tools/check_decls.py --files a.c b.h  # just these
    python tools/check_decls.py --summary        # counts per rule only

tools/pr_linkcheck.py runs check() on the files a PR touches and fails on any
hit, so this holds for every new match."""
import argparse
import pathlib
import re
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
import symnames as S  # noqa: E402

SDK_PREFIX = re.compile(
    r"^(OSi?|MIi?|DC|IC|SVC|GX[iSx]?|G2[Sx]?|G3X?|PXIi?|SNDi?|WMi?|WMSP|FSi?|CARDi?|CTRDGi?|PMi?|TPi?|"
    r"PADi?|EXIi?|INITi?|RTCi?|CPi?|FXi?|MATHi?|SPIi?|MICi?|NNSi?)_")
# SDK functions whose names carry no prefix.
SDK_NAMES = {"ARMProcessorMode"}
# One C declaration ending in `);` - return type, name, parameter list.
DECL = re.compile(r"^\s*(?:(?:extern|static|inline)\s+)*(?:const\s+|unsigned\s+|signed\s+|struct\s+|volatile\s+)*"
                  r"[A-Za-z_]\w*[\s\*]+(?:const\s*\**\s*)?([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*;", re.S)
# One extern data declaration: `extern <type> name[...];` with no parameter list.
DATA = re.compile(r"^\s*extern\s+[^;(){}=]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*;", re.S)
KEYWORDS = {"void", "int", "char", "short", "long", "unsigned", "signed", "const", "volatile",
            "struct", "union", "enum", "return", "sizeof", "if", "while", "for", "switch", "else",
            "do", "case", "goto"}
CPP_HINT = re.compile(r"::|\bclass\s+\w|\bnamespace\b|\btemplate\s*<|\boperator\b|\bnew\b|\bdelete\b"
                      r"|\b\w+\s*&\s*\w+\s*[,)]|\bthis\b")
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def _strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def _statements(text):
    """[(stmt, start_line, depth)] for each `;`-terminated statement, with the brace depth it sits at.
    Preprocessor lines are dropped; extern "C" { and namespace X { do not open a level."""
    code = _strip_comments(text)
    out, depth, buf, start, line = [], 0, "", 1, 1
    for ch in code:
        if ch == "\n":
            line += 1
        if not buf.strip():
            start = line
        buf += ch
        if ch == "{":
            if depth == 0 and re.search(r'(extern\s+"C"|namespace\s+\w*)\s*\{$', buf):
                buf = ""
                continue
            depth += 1
            buf = ""
        elif ch == "}":
            depth = max(0, depth - 1)
            buf = ""
        elif ch == ";":
            stmt = "\n".join(l for l in buf.split("\n") if not l.strip().startswith("#"))
            out.append((stmt, start, depth))
            buf = ""
        elif ch == "\n" and buf.strip().startswith("#"):
            buf = ""
    return out


def _decl_name(stmt):
    m = DECL.match(stmt)
    if m and "=" not in stmt and m.group(1) not in KEYWORDS and not re.match(r"\s*typedef\b", stmt):
        # `return foo(x);` and `x = f(y);` inside a body are calls, not declarations
        if not re.match(r"\s*(return|else|case|goto|do)\b", stmt):
            return m.group(1)
    return None


def top_level_decls(text, inner=False):
    """[(name, line_no)] of function prototypes outside any function body (or anywhere, if inner)."""
    out = []
    for stmt, start, depth in _statements(text):
        if depth and not inner:
            continue
        name = _decl_name(stmt)
        if name:
            out.append((name, start))
    return out


def data_decls(text):
    """[(name, line_no)] of `extern` data declarations (at any depth)."""
    out = []
    for stmt, start, depth in _statements(text):
        if re.match(r"\s*extern\s", stmt) and "(" not in stmt:
            m = DATA.match(stmt)
            if m and m.group(1) not in KEYWORDS:
                out.append((m.group(1), start))
    return out


def _headers():
    return sorted((REPO / "include").rglob("*.h"))


_IDX = {}


def _index(kind):
    """{name: first header} for kind 'func' (prototypes), 'data' (extern data) or 'type'."""
    if kind not in _IDX:
        idx = {}
        for h in _headers():
            rel = h.relative_to(REPO).as_posix()
            text = h.read_text(encoding="utf-8", errors="ignore")
            names = {"func": lambda: top_level_decls(text), "data": lambda: data_decls(text),
                     "type": lambda: defined_types(text).items()}[kind]()
            for name, _ in names:
                idx.setdefault(name, rel)
        _IDX[kind] = idx
    return _IDX[kind]


def header_index():
    """{function name: first header path that declares it}."""
    return _index("func")


def type_index():
    """{type name: first header that defines it}."""
    return _index("type")


TYPE_DEF = re.compile(r"\}\s*(\w+)\s*;|\btypedef\s+(?:struct|union|enum)\s+(\w+)\s+\w+\s*;"
                      r"|^\s*(?:typedef\s+)?(?:struct|union)\s+(\w+)\s*\{|\btypedef\s+[^;{}()]*?\b(\w+)\s*;", re.M)
BASIC_TYPES = {"u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "vu8", "vu16", "vu32", "vu64",
               "vs8", "vs16", "vs32", "vs64", "BOOL"}


def defined_types(text):
    """{type name: line} for every struct/union/typedef name defined at file scope in `text`."""
    code = _strip_comments(text)
    # brace depth before each character
    depth, d = [0] * (len(code) + 1), 0
    for i, ch in enumerate(code):
        depth[i] = d
        if ch == "{":
            d += 1
        elif ch == "}":
            d = max(0, d - 1)
    depth[len(code)] = d
    out = {}
    for m in TYPE_DEF.finditer(code):
        # `} name;` must close a file-scope definition; the others must start at file scope
        at = m.start() + 1 if m.group(1) else m.start()
        if depth[at] != 0:
            continue
        name = next(g for g in m.groups() if g)
        if name in KEYWORDS:
            continue
        out.setdefault(name, code.count("\n", 0, m.start()) + 1)
    return out


_CLOSURE = {}


def include_closure(path):
    """Repo-relative paths of every header `path` includes, directly or through other headers."""
    path = pathlib.Path(path)
    key = path.as_posix()
    if key in _CLOSURE:
        return _CLOSURE[key]
    _CLOSURE[key] = set()
    seen = set()
    try:
        text = path.read_text(encoding="utf-8", errors="ignore")
    except OSError:
        return seen
    for inc in INCLUDE.findall(_strip_comments(text)):
        for base in (REPO, REPO / "include", path.parent):
            cand = (base / inc).resolve()
            if cand.is_file():
                try:
                    rel = cand.relative_to(REPO).as_posix()
                except ValueError:
                    break
                seen.add(rel)
                seen |= include_closure(cand)
                break
    _CLOSURE[key] = seen
    return seen


def _allowed(lines, line):
    return any("check_decls: allow" in l for l in lines[max(0, line - 4):line])


def check(paths, idx=None, cpu=None):
    """[(path, line, rule, message)] for each file in `paths` (repo-relative or absolute,
    inside the repo or not: a scratch copy elsewhere is reported by its absolute path).
    `cpu` overrides the path rule (symnames.cpu_of_path) for the NOHDR row lookup."""
    idx = header_index() if idx is None else idx
    didx, tidx = _index("data"), type_index()
    hits = []
    for p in paths:
        p = pathlib.Path(p)
        full = p if p.is_absolute() else REPO / p
        try:
            rel = full.resolve().relative_to(REPO.resolve()).as_posix()
        except ValueError:
            rel = full.as_posix()
        is_h = full.suffix == ".h"
        text = full.read_text(encoding="utf-8", errors="ignore")
        lines = text.split("\n")

        def hit(line, rule, msg):
            if not _allowed(lines, line):
                hits.append((rel, line, rule, msg))

        for name, line in top_level_decls(text, inner=not is_h):
            if name in idx and idx[name] != rel:
                hit(line, "REDECL", f"{name} is declared in {idx[name]}; include it")
            elif name not in idx and (SDK_PREFIX.match(name) or name in SDK_NAMES):
                hit(line, "SDKDECL", f"{name} is an SDK function; declare it in include/nitro/")
        for name, line in data_decls(text):
            if name in didx and didx[name] != rel:
                hit(line, "EXTDATA", f"{name} is declared in {didx[name]}; include it and use its type")
        for name, line in defined_types(text).items():
            if name in BASIC_TYPES and rel != "include/nds/types.h":
                hit(line, "DUPTYPE", f"private typedef of {name}; include include/nds/types.h")
            elif name in tidx and tidx[name] != rel and name not in BASIC_TYPES:
                hit(line, "DUPTYPE", f"{name} is defined in {tidx[name]}; use that one")
        if not is_h:
            closure = include_closure(full)
            rows = S.symbol_rows(cpu or S.cpu_of_path(full))
            for name, line, _ in S.file_definitions(text):
                if name in rows and name in idx and idx[name] not in closure:
                    hit(line, "NOHDR",
                        f"{name} is declared in {idx[name]} but this file does not include it")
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
    files = args.files or (sorted(str(p) for d in ("arm9", "arm7") for p in (REPO / "src" / d).rglob("*")
                                  if p.suffix in (".c", ".cpp"))
                           + [str(h) for h in _headers()])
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
