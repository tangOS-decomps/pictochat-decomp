// decomp: module=unk_autoload_0 addr=0x02337440 name=MIi_CpuClear32
// flags: -O4,p -noThumb
#include "include/nitro/mi/memory.h"

// Runtime word-fill primitive. This was assembly in the original runtime.
asm void MIi_CpuClear32(u32 data, void *destp, u32 size)
{
    add ip, r1, r2
loop:
    cmp r1, ip
    stmltia r1!, {r0}
    blt loop
    bx lr
}
