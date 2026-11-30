// decomp: module=unk_autoload_0 addr=0x02337424 name=MIi_CpuCopy16
// flags: -noThumb
#include "include/nitro/mi/memory.h"

// Halfword copy of `size` bytes from `srcp` to `destp`. The SDK writes this
// one in assembly; the loop counter is compared signed (`lt`).

asm void MIi_CpuCopy16(const void *srcp, void *destp, u32 size)
{
    mov     r12, #0
@loop:
    cmp     r12, r2
    ldrlth  r3, [r0, r12]
    strlth  r3, [r1, r12]
    addlt   r12, r12, #2
    blt     @loop
    bx      lr
}
