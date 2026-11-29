// decomp: module=arm7 addr=0x022c6fac name=MIi_CpuCopy16
// flags: -noThumb
#include "include/nitro/mi/memory.h"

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
