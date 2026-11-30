// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 0xc (CpuFastSet).

#pragma thumb on
asm void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData)
{
    swi 0xc
    bx lr
}
