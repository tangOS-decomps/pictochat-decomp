# config/

Intended to hold `dsd`-format per-module symbol/relocation/delink config
(`config.yaml`, `symbols.txt`, `relocs.txt`, `delinks.txt` per module -
`arm9/`, `arm7/`), the same role this directory plays in `sm64ds-decomp`.

**Not yet populated.** `dsd init` doesn't complete for this title yet - it
finds 7 functions in the tiny `main` module and then terminates on an
unusual epilogue shape before producing config output. See
[../notes/pictochat-layout.md](../notes/pictochat-layout.md) for the full
story and [../notes/ghidra-setup.md](../notes/ghidra-setup.md) for how
function/symbol information is being tracked in the meantime (Ghidra's own
analysis, in `ghidra_project/`).

Revisiting this - either by fixing/working around the `dsd init` issue, or by
exporting Ghidra's analysis into these files by hand - is a reasonable next
step once a few functions are matched by hand and the shape of the codebase
is better understood.

## file_map.json: which source file each function belongs to

`file_map.json` lists the original source files the ROM was built from, for both
CPUs: one entry per file with its path under `src/<cpu>/`, its members in ROM
order, its ROM range, the evidence for the grouping, a confidence level, the
command-line flags most members use (with per-function overrides) and notes.
`functions` are the members that were matched when the map was made and
`members_unmatched` the rest; every tool treats both as members of the file. An
entry with no matched member is a placeholder, so a future match already knows
which file it goes into.

mwccarm 2.0/sp1 emits functions in source order, so a whole file lists its
functions in ROM-ascending order; `tools/pr_linkcheck.py` fails ORDER when the
compiled object disagrees. `tools/check_placement.py` fails a function that sits
in a file the map does not assign it to, and `tools/merge_files.py` builds a
mapped file from one-function files (`--entry`, `--all`) or adds a new match to
its mapped file (`--add`).

Confidence: `certain` and `high` groups follow a reference SDK source file
(pokediamond's NitroSDK). Every `guess` edge (prefix runs, call and table links,
stretches between two SDK files) is a hypothesis about where one original file
ended and the next began (rulebook 5.1.23): nothing in the bytes proves it, and a
later finding (a reference file, a static helper shared across the edge, a
section-order test) can move it. Change an edge in this file, with the evidence
in `notes`, rather than typing a different path by hand anywhere else.
`conflicts` lists the places the map lane could not settle.

`tools/rename.py` renames a function here too, so names stay in step with
symbols.txt.
