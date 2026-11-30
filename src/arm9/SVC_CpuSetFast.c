#include "include/nitro/os/systemCall.h"

#pragma thumb on
asm void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData) {
    swi 0xc
    bx lr
}
