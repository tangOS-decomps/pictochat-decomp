"""Shared helpers for the function-name tables (config/{arm9,arm7}/symbols.txt) and
the one link from a source file to its functions. One reader/writer so every tool
agrees on the format, on what a placeholder is, and on which functions a file holds.

symbols.txt is the original record of every function's name, module, address and
size (one row per function, names unique per CPU). A source file says nothing about
addresses: it is tied to its functions by the functions it DEFINES, each looked up
by name in its CPU's table (file_functions / all_file_functions below). A new match
of FUN_0232abcd just defines FUN_0232abcd (already a row); a rename edits the row,
the definition and the callers together (tools/rename.py).

symbols.txt line format (unchanged, chaos_db_ci.py and pr_linkcheck.py parse it):
    name=<name> module=<module> addr=0x<8 hex> size=0x<hex>
"""
import pathlib
import re

REPO = pathlib.Path(__file__).resolve().parent.parent
CONFIG = REPO / "config"
SRC = REPO / "src"
CPUS = ("arm9", "arm7")

SYM_RE = re.compile(
    r"^name=(\S+)\s+module=(\S+)\s+addr=0x([0-9a-fA-F]+)\s+size=0x([0-9a-fA-F]+)\s*$")

# A Ghidra placeholder (FUN_0232abcd) or a tool-made name that carries its own
# address (msl_runtime_02339e6c, G_0234a120): the name says where, not what.
_ADDR_TAIL = re.compile(r"(?:^|_)[0-9a-fA-F]{8}$")
_PLACEHOLDER_WORD = re.compile(r"^(?:FUN|func|sub|thunk|LAB|DAT|PTR|G|D|data|unk)_", re.I)


def cpu_of(module):
    return "arm7" if module == "arm7" else "arm9"


def _ident_placeholder(part):
    part = part.strip()
    if not part:
        return False
    return bool(_ADDR_TAIL.search(part)) or bool(
        _PLACEHOLDER_WORD.match(part) and re.search(r"[0-9a-fA-F]{6,}", part))


def _mangled_parts(name):
    """Identifier parts of a mangled C++ name (Itanium or CodeWarrior), or None."""
    if name.startswith("_Z"):
        # Every <length><identifier> source-name in the mangling.
        parts, i = [], 2
        while i < len(name):
            if name[i].isdigit() and (i == 0 or not name[i - 1].isdigit()):
                j = i
                while j < len(name) and name[j].isdigit():
                    j += 1
                n = int(name[i:j])
                if 0 < n <= len(name) - j:
                    parts.append(name[j:j + n])
                    i = j + n
                    continue
            i += 1
        return parts
    m = re.match(r"^(__\w+?|\w+?)__(\d|Q\d|F)", name)
    if m:
        parts = [m.group(1)]
        for ln, rest in re.findall(r"(\d+)([A-Za-z_]\w*)", name[len(m.group(1)) + 2:]):
            parts.append(rest[:int(ln)])
        return parts
    return None


def is_placeholder(name):
    """True when a name does not say what the function is (rulebook 14.4.18)."""
    parts = _mangled_parts(name)
    if parts:
        return any(_ident_placeholder(p) for p in parts)
    return _ident_placeholder(name)


def read_symbols(cpu):
    """(lines, rows): raw lines and [{i, name, module, addr, size}] for one CPU."""
    p = CONFIG / cpu / "symbols.txt"
    lines = p.read_text(encoding="utf-8").splitlines() if p.is_file() else []
    rows = []
    for i, line in enumerate(lines):
        m = SYM_RE.match(line.strip())
        if m:
            rows.append({"i": i, "name": m.group(1), "module": m.group(2),
                         "addr": int(m.group(3), 16), "size": int(m.group(4), 16)})
    return lines, rows


def format_row(name, module, addr, size):
    return f"name={name} module={module} addr=0x{addr:08x} size=0x{size:x}"


def write_symbols(cpu, lines):
    (CONFIG / cpu / "symbols.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")


def src_files():
    return sorted(p for p in SRC.rglob("*") if p.suffix in (".c", ".cpp"))


# ---------------------------------------------------------------------------
# File -> functions: which functions a source file defines, and where they live.
#
# A file is tied to its target functions by the functions it DEFINES: every
# top-level definition (plain, `asm`, `static`) is looked up by name in its CPU's
# symbols.txt. The CPU comes from the path (src/arm7/... -> arm7, anything else
# -> arm9) or from the caller. A definition with no row is either a local helper
# the compiler inlines (allowed only when it is `static` or `inline`) or a mistake
# (a typo, a file in the wrong CPU dir); `unmapped_definitions()` reports both
# and `sync_names.py --check` fails on the second kind.
# ---------------------------------------------------------------------------

# Comments and string/char literals, blanked before the top-level scan.
_SKIP_RE = re.compile(
    r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
# A preprocessor directive with its backslash continuations.
_PP_RE = re.compile(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", re.M)
_IDENT_BEFORE_PAREN = re.compile(r"([A-Za-z_]\w*)\s*$")
_LOCAL_RE = re.compile(r"\b(?:static|inline|__inline|__inline__)\b")
_NOT_FUNC = re.compile(r"^\s*typedef\b")
_KEYWORDS = frozenset(("if", "while", "for", "switch", "return", "sizeof", "__declspec",
                       "__attribute__", "asm", "__asm"))
NONMATCHING_RE = re.compile(r"^//\s*NONMATCHING:", re.M)


def _blank(text):
    """text with comments, literals and preprocessor lines turned into spaces
    (newlines kept, so offsets and line numbers still line up)."""
    keep_nl = lambda m: re.sub(r"[^\n]", " ", m.group(0))  # noqa: E731
    return _PP_RE.sub(keep_nl, _SKIP_RE.sub(keep_nl, text))


def _def_name(chunk):
    """Function name if `chunk` (the text before a top-level `{`) is a function
    definition's head, else None."""
    head = chunk.rstrip()
    if not head.endswith(")") or _NOT_FUNC.match(head):
        return None
    # Walk back to the `(` that opens the final parameter list.
    depth, i = 0, len(head) - 1
    while i >= 0:
        c = head[i]
        if c == ")":
            depth += 1
        elif c == "(":
            depth -= 1
            if depth == 0:
                break
        elif depth == 0 and c == "=":
            return None
        i -= 1
    if i < 0:
        return None
    before = head[:i]
    if "=" in before.replace("==", ""):
        return None
    m = _IDENT_BEFORE_PAREN.search(before)
    if m:
        return None if m.group(1) in _KEYWORDS else m.group(1)
    if before.rstrip().endswith(")"):
        # A function returning a function pointer: `T (*name(args))(more)`.
        m = re.search(r"([A-Za-z_]\w*)\s*\(", before[before.find("("):])
        if m and m.group(1) not in _KEYWORDS:
            return m.group(1)
    return None


def file_definitions(text):
    """[(name, line, local)] for every top-level function definition in C source
    `text`, in file order, each name once (the first definition wins, so an
    `#ifdef NONMATCHING` / `#else` pair counts once). `local` is True for a
    `static` or `inline` definition. Prototypes, calls and data are not included."""
    s = _blank(text)
    out, seen = [], set()
    # One entry per open brace: True for a wrapper block (`extern "C" {`, `namespace x {`)
    # whose body is still top level, False for any other block.
    stack, start = [], 0
    for m in re.finditer(r"[{};]", s):
        c, pos = m.group(0), m.start()
        top = not any(not w for w in stack)
        if top and c == ";":
            start = pos + 1
        elif c == "{":
            wrapper = False
            if top:
                chunk = s[start:pos]
                # literals are blanked, so `extern "C"` reads as `extern` here
                wrapper = bool(_WRAPPER_RE.fullmatch(chunk.strip()))
                name = None if wrapper else _def_name(chunk)
                if name and name not in seen:
                    seen.add(name)
                    npos = start + chunk.rfind(name, 0, len(chunk.rstrip()))
                    head = chunk[:npos - start]
                    out.append((name, s.count("\n", 0, npos) + 1, bool(_LOCAL_RE.search(head))))
                if wrapper:
                    start = pos + 1
            stack.append(wrapper)
        elif c == "}":
            if not stack:
                raise ValueError(f"unbalanced braces: extra '}}' at line {s.count(chr(10), 0, pos) + 1}"
                                 " (a brace opened in each #if branch?); file functions cannot be read")
            stack.pop()
            if not any(not w for w in stack):
                start = pos + 1
    if stack:
        raise ValueError(f"unbalanced braces: {len(stack)} '{{' never closed (a brace opened in "
                         "each #if branch?); file functions cannot be read")
    return out


_WRAPPER_RE = re.compile(r"extern|namespace(?:\s+\w+)?")


def cpu_of_path(path):
    """'arm7' or 'arm9' for a source path.

    Inside the repo, a file under src/ or drafts/ takes its CPU from the top folder
    below it: src/arm7/wl/wl_mac.c is arm7, src/arm9/x/arm7/y.c is arm9. Anywhere
    else (a scratch copy, a file outside the repo) the folder after the last `src`
    decides when there is one, otherwise any folder named exactly `arm7` (so
    `arm7_rev/` does not count). No match means arm9."""
    p = pathlib.Path(path)
    try:
        full = p.resolve()
    except OSError:
        full = p
    try:
        parts = full.relative_to(REPO.resolve()).parts
        if len(parts) > 2 and parts[0] in ("src", "drafts"):
            return "arm7" if parts[1] == "arm7" else "arm9"
    except ValueError:
        parts = full.parts
    dirs = parts[:-1]
    tops = [i for i, d in enumerate(dirs) if d == "src" and i + 1 < len(dirs)]
    if tops:
        return "arm7" if dirs[tops[-1] + 1] == "arm7" else "arm9"
    return "arm7" if "arm7" in dirs else "arm9"


_ROWS = {}


def symbol_rows(cpu):
    """{name: row} for one CPU's symbols.txt, re-read when the file changes."""
    p = CONFIG / cpu / "symbols.txt"
    try:
        st = p.stat()
        stamp = (st.st_mtime_ns, st.st_size)
    except OSError:
        stamp = None
    hit = _ROWS.get(cpu)
    if hit is None or hit[0] != stamp:
        hit = (stamp, {r["name"]: r for r in read_symbols(cpu)[1]})
        _ROWS[cpu] = hit
    return hit[1]


def _text_of(path, text):
    if text is not None:
        return text
    return pathlib.Path(path).read_text(encoding="utf-8", errors="replace")


def file_functions(path, text=None, cpu=None):
    """[(name, module, addr, size)] for the functions `path` defines that have a row
    in its CPU's symbols.txt, in file order. This is the file -> function link
    every tool uses: the row is the original, the definition is the key."""
    rows = symbol_rows(cpu or cpu_of_path(path))
    out = []
    for name, _, _ in file_definitions(_text_of(path, text)):
        r = rows.get(name)
        if r is not None:
            out.append((name, r["module"], r["addr"], r["size"]))
    return out


def primary_function(path, text=None, cpu=None):
    """The first function the file defines that has a row (what the first
    `// decomp:` marker used to name in a multi-function file).
    (name, module, addr, size) or None."""
    fns = file_functions(path, text, cpu)
    return fns[0] if fns else None


def unmapped_definitions(path, text=None, cpu=None):
    """[(name, line, local)] for definitions with no row in the file's CPU table.
    A `local` one (static/inline) is an inlined helper and fine; any other is an
    error: a typo, a rename that missed the row, or a file in the wrong CPU dir."""
    rows = symbol_rows(cpu or cpu_of_path(path))
    return [d for d in file_definitions(_text_of(path, text)) if d[0] not in rows]


def is_nonmatching(text):
    """True when the file holds any `// NONMATCHING:` line (some function in it is
    parked). Which functions: parked_functions()."""
    return bool(NONMATCHING_RE.search(text))


def parked_functions(path, text=None, cpu=None):
    """Names of the functions a `// NONMATCHING:` line parks (tools/nonmatching.py).

    A NONMATCHING line applies to the next definition after it that has a row in the
    file's CPU table (a static helper in between does not take it), and to that one
    function only: the other functions of a multi-function file still count as
    matched."""
    text = _text_of(path, text)
    marks = [text.count("\n", 0, m.start()) + 1 for m in NONMATCHING_RE.finditer(text)]
    if not marks:
        return set()
    rows = symbol_rows(cpu or cpu_of_path(path))
    defs = [(line, name) for name, line, _ in file_definitions(text) if name in rows]
    out = set()
    for mark in marks:
        nxt = next((name for line, name in defs if line > mark), None)
        if nxt is not None:
            out.add(nxt)
    return out


def matched_functions(path, text=None, cpu=None):
    """file_functions() without the parked ones: what the file byte-matches."""
    text = _text_of(path, text)
    parked = parked_functions(path, text, cpu)
    return [f for f in file_functions(path, text, cpu) if f[0] not in parked]


def all_file_functions(files=None):
    """{path: [(name, module, addr, size)]} for every src file (or `files`)."""
    return {p: file_functions(p) for p in (src_files() if files is None else files)}


def consistency_problems(files=None):
    """Every way src/ and symbols.txt can disagree, as printable lines ([] = clean):
      * a non-static definition with no row in its CPU's table (a typo, a rename
        that missed the row, or a file in the wrong CPU dir - named when the other
        CPU's table has the name);
      * a file that defines no function with a row (nothing ties it to the ROM);
      * one name defined by two files of the same CPU;
      * one name on two rows of a CPU's table.
    Static/inline definitions with no row are inlined helpers and are allowed."""
    problems = []
    for cpu in CPUS:
        seen = {}
        for r in read_symbols(cpu)[1]:
            if r["name"] in seen:
                problems.append(f"config/{cpu}/symbols.txt: name {r['name']} on two rows "
                                f"(0x{seen[r['name']]:08x} and 0x{r['addr']:08x})")
            seen[r["name"]] = r["addr"]
    owner = {}
    for p in (src_files() if files is None else files):
        rel = p.relative_to(REPO).as_posix() if p.is_absolute() else pathlib.Path(p).as_posix()
        cpu = cpu_of_path(p)
        other = "arm9" if cpu == "arm7" else "arm7"
        text = _text_of(p, None)
        for name, line, local in unmapped_definitions(p, text, cpu):
            if local:
                continue
            if name in symbol_rows(other):
                problems.append(f"{rel}:{line}: {name} is an {other} function "
                                f"(config/{other}/symbols.txt) but the file is in an {cpu} dir")
            else:
                problems.append(f"{rel}:{line}: {name} has no row in config/{cpu}/symbols.txt "
                                f"(typo, or rename the row with tools/rename.py; a helper "
                                f"the compiler inlines must be static)")
        fns = file_functions(p, text, cpu)
        if not fns:
            problems.append(f"{rel}: defines no function that has a row in "
                            f"config/{cpu}/symbols.txt")
        for name, module, addr, _ in fns:
            prev = owner.setdefault((cpu, name), rel)
            if prev != rel:
                problems.append(f"{rel}: {name} ({module} 0x{addr:08x}) is also defined "
                                f"in {prev}")
    return problems


# The retired `// decomp: module= addr= name=` line. Nothing reads it any more;
# drafts written before the switch still carry one, and strip_legacy_marker()
# drops it when such a draft is landed.
LEGACY_MARKER_RE = re.compile(r"^//\s*decomp:\s*module=\S+\s+addr=0x[0-9a-fA-F]+\s+name=\S+[^\n]*\n?",
                              re.MULTILINE)


def strip_legacy_marker(text):
    """text without any `// decomp:` marker line; a blank line left at the very
    top by a removed first-line marker goes too."""
    starts_with_marker = bool(LEGACY_MARKER_RE.match(text))
    out = LEGACY_MARKER_RE.sub("", text)
    if starts_with_marker:
        out = out.lstrip("\r\n")
    return out


# ---------------------------------------------------------------------------
# Top-level chunks: a source file as a list of line ranges (blank, comment,
# preprocessor, declaration, function definition). tools/merge_files.py builds
# whole files from these, and function_source() cuts one function back out.
# ---------------------------------------------------------------------------

def top_level_chunks(text):
    """[{kind, start, end, names}] covering every line of `text` (0-based, inclusive
    line indices, in order). kind is 'blank', 'comment', 'pp' (a preprocessor line
    with its continuations), 'code' (a top-level declaration, typedef, struct or
    data definition, up to its `;`) or 'func' (a function definition, head to the
    closing brace; `names` = the functions it defines). Raises ValueError on an
    `extern "C" {` / `namespace {` wrapper, which no src file uses."""
    lines = text.split("\n")
    blines = _blank(text).split("\n")
    defs = {}
    for name, line, local in file_definitions(text):
        defs.setdefault(line - 1, []).append((name, local))
    out = []
    i, n = 0, len(lines)
    in_pp = False
    while i < n:
        b = blines[i].strip()
        o = lines[i].strip()
        if in_pp or (not b and o.startswith("#")):
            out.append({"kind": "pp", "start": i, "end": i, "names": []})
            in_pp = lines[i].rstrip("\r").endswith("\\")
            i += 1
            continue
        if not b:
            out.append({"kind": "blank" if not o else "comment", "start": i, "end": i, "names": []})
            i += 1
            continue
        start, depth, acc = i, 0, []
        while i < n:
            bl = blines[i]
            acc.append(bl)
            depth += bl.count("{") - bl.count("}")
            tail = "\n".join(acc).rstrip()
            if depth == 0 and tail.endswith(";"):
                break
            if depth == 0 and tail.endswith("}"):
                head = tail[:tail.find("{")]
                if _WRAPPER_RE.fullmatch(head.strip()):
                    raise ValueError(f"line {start + 1}: extern \"C\" / namespace block; "
                                     "top_level_chunks does not split these")
                if _def_name(head):
                    break
            if depth < 0:
                raise ValueError(f"line {i + 1}: unbalanced braces")
            i += 1
        if depth != 0:
            raise ValueError(f"line {start + 1}: block never closes")
        end = min(i, n - 1)
        names = [nm for ln in range(start, end + 1) for nm, _ in defs.get(ln, [])]
        out.append({"kind": "func" if names else "code", "start": start, "end": end, "names": names})
        i = end + 1
    return out


def function_source(path, name, text=None, cpu=None):
    """The file's text with every OTHER function that has a row in its CPU table
    removed (its definition and the comment lines directly above it): a one-function
    view of a whole file that still compiles on its own (includes, declarations and
    static helpers kept). None when the file does not define `name`."""
    text = _text_of(path, text)
    rows = symbol_rows(cpu or cpu_of_path(path))
    chunks = top_level_chunks(text)
    if not any(name in c["names"] for c in chunks):
        return None
    lines = text.split("\n")
    drop = set()
    for k, c in enumerate(chunks):
        if c["kind"] != "func" or name in c["names"] or not any(nm in rows for nm in c["names"]):
            continue
        drop.update(range(c["start"], c["end"] + 1))
        j = k - 1
        while j >= 0 and chunks[j]["kind"] == "comment":
            drop.update(range(chunks[j]["start"], chunks[j]["end"] + 1))
            j -= 1
    return "\n".join(l for i, l in enumerate(lines) if i not in drop)


_SOURCE_INDEX = {}


def source_of(name, cpu):
    """Path of the src file that defines `name` (a row of `cpu`'s table), or None.
    Whole files hold many functions, so a function's file is found by what the
    files define, not by its file name."""
    if cpu not in _SOURCE_INDEX:
        idx = {}
        for p in src_files():
            if cpu_of_path(p) != cpu:
                continue
            for nm, _, _, _ in file_functions(p, cpu=cpu):
                idx.setdefault(nm, p)
        _SOURCE_INDEX[cpu] = idx
    p = _SOURCE_INDEX[cpu].get(name)
    return p if p is not None and p.is_file() else None


# ---------------------------------------------------------------------------
# config/file_map.json: which original source file each function belongs to.
# ---------------------------------------------------------------------------
FILE_MAP = CONFIG / "file_map.json"
_MAP = {}


def load_file_map():
    """The parsed config/file_map.json ({} when absent), re-read when it changes."""
    import json
    try:
        st = FILE_MAP.stat()
        stamp = (st.st_mtime_ns, st.st_size)
    except OSError:
        return {}
    if _MAP.get("stamp") != stamp:
        _MAP["stamp"] = stamp
        _MAP["data"] = json.loads(FILE_MAP.read_text(encoding="utf-8"))
    return _MAP["data"]


def map_members(entry):
    """Every member of a file_map entry (matched when mapped or not), ROM order not
    implied: `functions` + `members_unmatched`."""
    return list(entry.get("functions", [])) + list(entry.get("members_unmatched", []))


def map_entries():
    return load_file_map().get("files", [])


def mapped_entry(cpu, name):
    """The file_map entry that holds function `name` of `cpu`, or None."""
    fm = load_file_map()
    idx = _MAP.get("by_name")
    if idx is None or _MAP.get("by_name_stamp") != _MAP.get("stamp"):
        idx = {}
        for e in fm.get("files", []):
            for nm in map_members(e):
                idx[(e["cpu"], nm)] = e
        _MAP["by_name"], _MAP["by_name_stamp"] = idx, _MAP.get("stamp")
    return idx.get((cpu, name))


def mapped_path(cpu, name):
    """REPO-relative posix path the map assigns function `name` to, or None."""
    e = mapped_entry(cpu, name)
    return e["path"] if e else None


def entry_for_path(rel):
    """The file_map entry whose path is `rel` (repo-relative, posix), or None."""
    for e in map_entries():
        if e["path"] == rel:
            return e
    return None


def rel_path(path):
    """Repo-relative posix path of `path`, or its absolute posix path outside the repo."""
    p = pathlib.Path(path)
    try:
        return p.resolve().relative_to(REPO.resolve()).as_posix()
    except (ValueError, OSError):
        return p.as_posix()
