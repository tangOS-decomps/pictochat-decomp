// decomp: module=main addr=0x02000d3c name=INITi_CpuClear32
#include "include/nitro/crt0.h"

asm void INITi_CpuClear32(register u32 data, register void *destp, register u32 size)
{
    add     ip, r1, r2
loop:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     loop
    bx      lr
}
