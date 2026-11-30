// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 6 (Halt).

#pragma thumb on
asm void SVC_Halt(void)
{
    swi 6
    bx lr
}
