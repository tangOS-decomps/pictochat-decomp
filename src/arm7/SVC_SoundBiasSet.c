// decomp: module=arm7 addr=0x022c3d4e name=SVC_SoundBiasSet
// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 8 (SoundBias) raising the bias, delay from the argument.

#pragma thumb on
asm void SVC_SoundBiasSet(int step)
{
    add r1, r0, #0
    mov r0, #1
    swi 8
    bx lr
}
