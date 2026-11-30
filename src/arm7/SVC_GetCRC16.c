// decomp: module=arm7 addr=0x022c3d74 name=SVC_GetCRC16
// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 0xe (GetCRC16).

#pragma thumb on
asm u16 SVC_GetCRC16(u32 start, const void *datap, u32 size)
{
    swi 0xe
    bx lr
}
