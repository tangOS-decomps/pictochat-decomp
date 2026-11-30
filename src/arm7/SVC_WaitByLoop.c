// decomp: module=arm7 addr=0x022c3d28 name=SVC_WaitByLoop
// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 3 (WaitByLoop).

#pragma thumb on
asm void SVC_WaitByLoop(s32 count)
{
    swi 3
    bx lr
}
