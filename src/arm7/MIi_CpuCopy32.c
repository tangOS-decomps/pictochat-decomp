// decomp: module=arm7 addr=0x022c6fdc name=MIi_CpuCopy32
// flags: -noThumb
#include "include/nitro/mi/memory.h"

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
