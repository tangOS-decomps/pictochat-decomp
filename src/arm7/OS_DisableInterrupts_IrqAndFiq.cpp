//cpp
// decomp: module=arm7 addr=0x022c6d6c name=OS_DisableInterrupts_IrqAndFiq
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
extern "C" unsigned int OS_DisableInterrupts_IrqAndFiq(void);
extern "C" asm unsigned int OS_DisableInterrupts_IrqAndFiq(void)
{
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
}
