// decomp: module=arm7 addr=0x022c6f94 name=MIi_CpuClear16
// flags: -noThumb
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
