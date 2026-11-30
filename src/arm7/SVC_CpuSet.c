// decomp: module=arm7 addr=0x022c3d68 name=SVC_CpuSet
// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 0xb (CpuSet).

#pragma thumb on
asm void SVC_CpuSet(const void *srcp, void *destp, u32 dmaCntData)
{
    swi 0xb
    bx lr
}
