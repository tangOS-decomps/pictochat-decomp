// decomp: module=arm7 addr=0x022c6d98 name=OS_GetProcMode
// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/OS_GetProcMode.c (named OS_GetProcMode there). Compiles byte-identical here too (verified: tools/match.py
// --func OS_GetProcMode --addr 0x022c6d98 --size 0xc --module arm7
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.
#include "include/nitro/os/system.h"

asm u32 OS_GetProcMode(void) { mrs r0, cpsr; and r0, r0, #0x1f; bx lr }

