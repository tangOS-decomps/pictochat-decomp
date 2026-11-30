// decomp: module=arm7 addr=0x022c6ff4 name=MIi_CpuClearFast
// flags: -noThumb
#include "include/nitro/mi/memory.h"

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
