// decomp: module=arm7 addr=0x022c3db0 name=SVC_GetVolumeTable
// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 0x1c (GetVolumeTable).

#pragma thumb on
asm u8 SVC_GetVolumeTable(int index)
{
    swi 0x1c
    bx lr
}
