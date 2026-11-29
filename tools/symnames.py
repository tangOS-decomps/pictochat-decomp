"""Shared helpers for the function-name tables (config/{arm9,arm7}/symbols.txt) and
the `// decomp:` markers in src/. One reader/writer so sync_names.py, rename.py,
gen_symbols.py and progress.py agree on the format and on what a placeholder is.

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
MARKER_RE = re.compile(
    r"^(//\s*decomp:\s*module=(\S+)\s+addr=0x([0-9a-fA-F]+)\s+name=)(\S+)", re.MULTILINE)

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


def src_markers():
    """[(path, module, addr, name)] for every marker in src/ (duplicates kept)."""
    out = []
    for p in src_files():
        for m in MARKER_RE.finditer(p.read_text(encoding="utf-8", errors="replace")):
            out.append((p, m.group(2), int(m.group(3), 16), m.group(4)))
    return out
