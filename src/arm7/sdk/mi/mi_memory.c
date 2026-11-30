// flags: -O4,p -noThumb
#include "include/nitro/mi/memory.h"

// HAND-ASM: fills size bytes at dest with a 16-bit value.

asm void MIi_CpuClear16(u16 data, void *destp, u32 size)
{
        mov     r3, #0
@loop:
        cmp     r3, r2
        strlth  r0, [r1, r3]
        addlt   r3, r3, #2
        blt     @loop
        bx      lr
}

// HAND-ASM: copies size bytes in 16-bit units.

asm void MIi_CpuCopy16(const void *srcp, void *destp, u32 size)
{
        mov     ip, #0
@loop:
        cmp     ip, r2
        ldrlth  r3, [r0, ip]
        strlth  r3, [r1, ip]
        addlt   ip, ip, #2
        blt     @loop
        bx      lr
}

// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/MIi_CpuClear32.c (named MIi_CpuClear32 there). Compiles byte-identical here too (verified: tools/match.py
// --func MIi_CpuClear32 --addr 0x022c6fc8 --size 0x14 --module arm7
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.
// HAND-ASM PRIMITIVE: byte-faithful asm-block match. This function was assembly
// in the original (SDK/runtime primitive: block copy, matrix/math, CP15, context
// switch, etc.), so there is no C to decompile it to -- the asm block is the
// faithful source. Counts as matched (asm-primitive policy), not a C transcription.

asm void MIi_CpuClear32(u32 data, void *destp, u32 size) {
    add ip, r1, r2
loop:
    cmp r1, ip
    stmltia r1!, {r0}
    blt loop
    bx lr
}

// HAND-ASM: copies size bytes in 32-bit units.

asm void MIi_CpuCopy32(const void *src, void *dest, unsigned int size)
{
        add     ip, r1, r2
@loop:
        cmp     r1, ip
        ldmltia r0!, {r2}
        stmltia r1!, {r2}
        blt     @loop
        bx      lr
}

// HAND-ASM: fills size bytes at dest with a word, 32 bytes per pass then by words.

asm void MIi_CpuClearFast(unsigned int data, void *dest, unsigned int size)
{
        stmfd   sp!, {r4-r9}
        add     r9, r1, r2
        mov     ip, r2, lsr #5
        add     ip, r1, ip, lsl #5
        mov     r2, r0
        mov     r3, r2
        mov     r4, r2
        mov     r5, r2
        mov     r6, r2
        mov     r7, r2
        mov     r8, r2
@loop32:
        cmp     r1, ip
        stmltia r1!, {r0, r2-r8}
        blt     @loop32
@loop4:
        cmp     r1, r9
        stmltia r1!, {r0}
        blt     @loop4
        ldmfd   sp!, {r4-r9}
        bx      lr
}
