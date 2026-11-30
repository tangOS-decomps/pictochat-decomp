# Matching conventions

Adopted from `sm64ds-decomp` - same standard the N64 `sm64` project and the
whole pret/decomp community holds to.

## What counts as a match

Source that, compiled with the pinned `mwccarm` version and flags, produces
object code **byte-identical** to the real binary - every instruction word,
and every relocation slot pointing at the correct destination.

What the gates check: `match.py`, `fdiff.py`, `verify_batch.py` and
`pr_linkcheck.py` compare bytes with the bytes each relocation occupies
wildcarded, so on their own they pass a call to the wrong function or a load of
the wrong global. The destination check is `tools/reloccheck.py`: it decodes what
the ROM holds at every relocation slot (ARM/Thumb branch target or pool word) and
compares it with the address the referenced symbol names. `verify_batch.py` and
`pr_linkcheck.py` run it on every byte match and fail on WRONG-TARGET;
UNRESOLVED (a name with no known address, e.g. a bare `G` or an SDK name nobody
has placed) is a warning to check by hand. `match.py` alone only checks names
that carry an address suffix. Run `python tools/reloccheck.py --files <path>`
before committing a match that calls anything or touches a global.

A name that spells an address must spell the TARGET's address: `G_0234a120`
means the global at 0x0234a120, never "the global used by the function at
0x0234a120". Name an unknown global after the pool word's value.

Nothing is "close enough." A function that's off by one instruction is not
matched - keep iterating, or leave it unmatched and move on rather than
committing a near-miss as if it were done.

## File extensions: the extension says the language

Plain C goes in a `.c` file: no `//cpp` line, no `extern "C"`. A function only
belongs in a `.cpp` file when the code really is C++ (a class or its methods, a
namespace, templates, references, a mangled symbol name); those files start with
`//cpp` so the tools compile them with `-lang c++`. The NitroSDK, NITRO-System and
most of PictoChat's own code are C. Do not invent C++ wrappers around SDK calls
(the old `IRQ::Disable()` and `CP15::FlushDataCache()` were just
`OS_DisableInterrupts()` and `DC_StoreRange()`).

## Declarations come from headers

Never type out a prototype for a function a header already declares, and never
declare an SDK function (OS_, MI_, DC_, GX_, SND_, WM_, NNS_ ...) in a `.c` file.
SDK prototypes live once in `include/nitro/<area>/<topic>.h`, laid out like the
real NitroSDK (`nitro/os/interrupt.h`, `nitro/os/cache.h`, `nitro/mi/memory.h`,
`nitro/snd/snd.h`, `nitro/wm/wm.h` ...), with the real SDK names and types. If the
one you need is missing, add it there, matching its definition in `src/`.
SDK structs (OSThread, OSAlarm, SNDExChannel ...) are defined once in a header too;
a private copy in a `.c` file is a bug even when it matches. The compiler flags
define `SDK_ARM9` or `SDK_ARM7`, so one header can hold a per-CPU difference.
`tools/check_decls.py` enforces this and `tools/pr_linkcheck.py` runs it on every
file a PR touches.

## Whole files, in ROM order

The source tree is being rebuilt as the original source files: one file per
original translation unit, at the path `config/file_map.json` gives it
(`src/<cpu>/<area>/<file>.c`, for example `src/arm9/sdk/os/os_mutex.c` or
`src/arm7/wl/wl_rssi.c`), holding all of that file's functions. The map
(config/README.md) records every function's file, the evidence for each grouping and
how sure it is; a `guess` edge is a hypothesis, so move it in the map with evidence,
never by typing a different path somewhere else.

- **ROM order.** mwccarm 2.0 emits functions in source order, so a file lists its
  functions in ROM-ascending order. `tools/pr_linkcheck.py` fails ORDER when the
  compiled object disagrees; the per-function byte compare alone cannot see it.
- **The CPU is the top folder.** `src/arm7/...` is ARM7 at any depth, everything
  under `src/arm9/` is ARM9. File stems are unique per CPU.
- **One `// flags:` line per file**, the command line most of its functions use;
  a function that needs another mode or opt level carries `#pragma thumb on|off` /
  `#pragma optimize_for_size on|off` inside `#pragma push` / `#pragma pop` around
  it, and so does any function with pragmas of its own.
- **Includes at the top**, once each. A declaration, macro or static helper sits
  with the first function that needs it.
- **Where a new match goes:** into its mapped file, at its ROM position. Bank it
  with `tools/ledger.py` (land.py does) or run
  `python tools/merge_files.py --add <your one-function file>`; either inserts it,
  creates the file if it is the first of its file to be matched, and re-verifies
  the whole file (every function, relocations, ORDER) before keeping it. Hand edits
  are fine too; the same gates check them. `tools/check_placement.py` fails a
  function in a file the map does not give it, with the map's path in the message.
- **`// NONMATCHING:` parks one function**, the next one defined after the line;
  the file's other functions still count as matched.

Until every entry is merged, functions not yet moved still sit in one-function
files directly in `src/arm9/` / `src/arm7/`, named after the function
(`OS_DisableInterrupts.c`, or `<name>_<hex_address>.c` when a name collides across
modules). `tools/merge_files.py --entry <path>` / `--all` folds them into their
whole files. check_placement allows a one-function file only while its function's
mapped file does not exist yet.

Name every function exactly as its row in `config/<cpu>/symbols.txt`; there is
nothing else to write. The file carries no address: every tool finds a file's
functions from the names it defines, looked up in its CPU's symbols.txt
(`tools/symnames.py`). A new match of `FUN_0232abcd` just defines
`FUN_0232abcd`, which is already a row. A helper the compiler inlines (no row of
its own) must be `static`; any other definition without a row fails
`tools/sync_names.py --check` and `tools/check_placement.py`.

Rename with `tools/rename.py OLD NEW` (or `--sheet` for a naming sheet): it
renames definition, externs, calls, the symbols.txt row, the name in
config/file_map.json and a one-function file named after the old name in one go,
records the evidence in config/names_ledger.tsv and re-verifies the touched files.
Do not hand-rename across files. A whole file keeps its topic name.

A function that takes an object pointer first (it looks like a method: the
pointer arrives in r0 and every access is an offset from it) is still plain C:
`void FUN_<addr>(Foo *self, ...)` with the pointer as an explicit first
parameter lands in the same register a C++ `this` would and compiles
identically. Do not invent a placeholder class or an `extern "C"` wrapper.

## Calls into code that runs from a copy

Some code is copied at boot and runs somewhere other than where it sits in the ROM
(the arm7 block from 0x022c0570 runs at its ROM address plus 0x01537a90, the
Reset/Boot block at ROM plus 0x0154f3b4, and a few arm7 tail calls land in a copy
0x332b0 above the real callee). A call or pointer to such a copy targets the run
address, so the extern is named after that address (`FUN_037fxxxx`, or `L_<addr>`
for a return address held in a pool word) with a comment naming the real function.
A direct `bl` between functions of the same copied block still uses the ROM name.
reloccheck has no veneer support either: a call that goes through a linker veneer
names the veneer's own `FUN_<addr>`, even for compiler runtime helpers.

## Functions missing from the table

config/<cpu>/symbols.txt started as a Ghidra export, which skipped tail-call stubs,
functions reached only through pointers, SVC stubs and much of the arm7 sound code.
`tools/census.py` finds them and `--extra` writes config/<cpu>/symbols_extra.txt,
which tools/funcs.py and tools/gen_symbols.py merge in. Re-run it before trusting the
function count. Not every hit is a function: 0x0233497a (the dead epilogue of
__dorounddecup) was dropped by hand, so check new rows before committing them.

## C++ Demangling & Class Indexing Tools

See `notes/cpp-naming-guide.md` for full details on Itanium C++ name mangling,
constructor/destructor variants, thunk signatures, and tool usage:

- `python tools/demangle.py <symbol>`: Demangle Itanium C++ names.
- `python tools/cpp_index.py`: Class-level summary and progress tracking.
- `python tools/cpp_rename.py`: Safely rename `FUN_ADDR` files to demangled symbol names (only for
  functions the binary really calls by a mangled name).
- `python tools/verify_mangled.py`: Batch verify C++ functions match byte-for-byte.

## Import knowledge, write code

You may use publicly known symbol names, struct layouts, or field offsets
(from community reverse-engineering of PictoChat/NitroSDK/TWL SDK) -
but all code in `src/` must be written from scratch against this project's own
extracted binary. Never paste source from another project.

## Workflow

1. Pick an unmatched function. `python tools/disasm.py --module <mod> --addr
   0x... --length 0x...` to read it (or open it in Ghidra - see
   `notes/ghidra-setup.md`).
2. Write C for it, including the headers it needs (include/nitro/... for SDK
   calls) rather than typing prototypes.
3. `python tools/match.py --c yourfile.c --func name --addr 0x... --size 0x..
   --module <mod>` and iterate until every word matches.
4. Bank it into its whole file: `python tools/merge_files.py --add yourfile.c` (or
   `tools/ledger.py` bank, which does the same), see "Whole files, in ROM order".
