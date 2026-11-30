// flags: -O4,p -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/os_wram_arm7.h"

// HAND-ASM: clears the cpsr I bit and returns its old value.

asm unsigned int OS_EnableInterrupts(void)
{
        mrs     r0, cpsr
        bic     r1, r0, #0x80
        msr     cpsr_c, r1
        and     r0, r0, #0x80
        bx      lr
}

// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/OS_DisableInterrupts.cpp. Compiles byte-identical here too (verified: tools/match.py
// --func OS_DisableInterrupts --addr 0x022c6d40 --size 0x14 --module arm7
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.
// HAND-ASM PRIMITIVE: byte-faithful asm-block match. This function was assembly
// in the original (SDK/runtime primitive: block copy, matrix/math, CP15, context
// switch, etc.), so there is no C to decompile it to -- the asm block is the
// faithful source. Counts as matched (asm-primitive policy), not a C transcription.

asm unsigned int OS_DisableInterrupts(void)
{
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/OS_RestoreInterrupts.cpp. Compiles byte-identical here too (verified: tools/match.py
// --func OS_RestoreInterrupts --addr 0x022c6d54 --size 0x18 --module arm7
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.
// HAND-ASM PRIMITIVE: byte-faithful asm-block match. This function was assembly
// in the original (SDK/runtime primitive: block copy, matrix/math, CP15, context
// switch, etc.), so there is no C to decompile it to -- the asm block is the
// faithful source. Counts as matched (asm-primitive policy), not a C transcription.

asm unsigned int OS_RestoreInterrupts(unsigned int)
{
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}

// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/OS_DisableInterrupts_IrqAndFiq.cpp. Compiles byte-identical here too (verified: tools/match.py
// --func OS_DisableInterrupts_IrqAndFiq --addr 0x022c6d6c --size 0x14 --module arm7
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.
// HAND-ASM PRIMITIVE: byte-faithful asm-block match. This function was assembly
// in the original (SDK/runtime primitive: block copy, matrix/math, CP15, context
// switch, etc.), so there is no C to decompile it to -- the asm block is the
// faithful source. Counts as matched (asm-primitive policy), not a C transcription.

asm unsigned int OS_DisableInterrupts_IrqAndFiq(void)
{
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
}

// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/OS_RestoreInterrupts_IrqAndFiq.cpp. Compiles byte-identical here too (verified: tools/match.py
// --func OS_RestoreInterrupts_IrqAndFiq --addr 0x022c6d80 --size 0x18 --module arm7
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.
// HAND-ASM PRIMITIVE: byte-faithful asm-block match. This function was assembly
// in the original (SDK/runtime primitive: block copy, matrix/math, CP15, context
// switch, etc.), so there is no C to decompile it to -- the asm block is the
// faithful source. Counts as matched (asm-primitive policy), not a C transcription.

asm unsigned int OS_RestoreInterrupts_IrqAndFiq(unsigned int)
{
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
}

// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/OS_GetProcMode.c (named OS_GetProcMode there). Compiles byte-identical here too (verified: tools/match.py
// --func OS_GetProcMode --addr 0x022c6d98 --size 0xc --module arm7
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.

asm u32 OS_GetProcMode(void) { mrs r0, cpsr; and r0, r0, #0x1f; bx lr }

void OS_SpinWait(int cycles)
{
    FUN_037fb7b8(cycles / 4);
}
