# C++ Naming Guide

This guide explains the C++ naming conventions and Itanium ABI mangling rules used in the PictoChat decompilation project (`pictochat-decomp`). Understanding these is essential for writing C++ code that matches the original symbols and vtable structures.

## 1. Itanium ABI Name Mangling Quick Reference

The compiler (`mwccarm`) uses the standard Itanium C++ ABI for mangling symbols.

*   `_Z` - Mangled name prefix. All C++ symbols start with this.
*   `N...E` - Nested name sequence (used for classes/namespaces). The `N` begins the nesting, `E` ends it.
*   **Length-Prefixed Names:** Identifiers are prefixed by their length in characters (e.g., `3IRQ` for `IRQ`, `4CP15` for `CP15`).

### Type Codes (Arguments & Returns)
*   `v` = `void`
*   `b` = `bool`
*   `c` = `char`
*   `h` = `unsigned char`
*   `s` = `short`
*   `t` = `unsigned short`
*   `i` = `int`
*   `j` = `unsigned int`
*   `l` = `long`
*   `m` = `unsigned long`
*   `x` = `long long`
*   `y` = `unsigned long long`
*   `f` = `float`
*   `d` = `double`

### Qualifiers
*   `P` = Pointer (`*`)
*   `R` = Reference (`&`)
*   `K` = `const`

### Examples
*   `_ZN3IRQ10DisableAllEv` &rarr; `IRQ::DisableAll(void)`
*   `_ZN4CP1514FlushDataCacheEjj` &rarr; `CP15::FlushDataCache(unsigned int, unsigned int)`

PictoChat ships without symbols, so a mangled name here is only ever a label someone coined.
Those two were early guesses for what turned out to be plain NitroSDK C functions
(`OS_DisableInterrupts_IrqAndFiq`, `DC_StoreRange`); config/names_ledger.tsv keeps the old
labels next to the real names. Nothing in src/ is C++ today.

## 2. Constructor & Destructor Variants

In C++, constructors and destructors have multiple variants in the compiled object file to handle virtual inheritance and allocation.

*   **Constructors:**
    *   `C1` - Complete object constructor.
    *   `C2` - Base object constructor.
    *   `C3` - Allocating constructor.
*   **Destructors:**
    *   `D0` - Deleting destructor (destroys the object and calls `delete`/deallocator).
    *   `D1` - Complete object destructor.
    *   `D2` - Base object destructor.

## 3. Thunks Explained

Thunks are small compiler-generated functions that adjust the `this` pointer before jumping to the actual function implementation.

*   `_ZThn<offset>_` - Non-virtual `this`-adjustment thunk.
*   `_ZTv<voff>_n<off>_` - Virtual `this`-adjustment thunk.

## 4. File Naming Conventions

The extension says the language (notes/matching-style.md, "File extensions"):

*   **Plain C goes in `.c`.** C linkage, no `extern "C"`, no `//cpp`. Almost everything in this
    game is C: the NitroSDK, NITRO-System and the game code.
*   **`.cpp` only for real C++.** Use it when the function needs a C++ feature (a class method,
    a namespace, a template, a reference, a mangled symbol the binary really calls). Put `//cpp`
    on the first line so the build compiles it as C++. `tools/check_decls.py` fails a `.cpp` with
    nothing C++ in it and a `.c` with `extern "C"` or `//cpp`.
*   **Declarations come from headers.** SDK functions are declared once in `include/nitro/...`;
    a source file includes the header instead of typing its own prototype.
*   **One function per file**, named after its symbol (e.g. `OS_DisableInterrupts.c`,
    `FUN_02320e14.c`).

The old class-consolidation scripts (`tools/consolidate_*.py`) wrapped C in `extern "C"` inside
`.cpp` class files; they are retired and must not be re-run.

## 5. Tooling Reference

*   **Demangle a Symbol:** `python tools/demangle.py _ZN4CP1514FlushDataCacheEjj`
*   **Class Summary / Index:** `python tools/cpp_index.py --class CP15`
*   **Rename Verified Functions:** `python tools/cpp_rename.py --dry-run`
*   **Batch-Verify Mangled Functions:** `python tools/verify_mangled.py`
