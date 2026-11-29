// decomp: module=unk_autoload_0 addr=0x0233740c name=MIi_CpuClear16
// flags: -noThumb
#include "include/nitro/mi/memory.h"

// Halfword fill of `size` bytes at `destp`. The SDK writes this one in
// assembly; the loop counter is compared signed (`lt`).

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
