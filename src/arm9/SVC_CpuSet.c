#include "include/nitro/os/systemCall.h"

#pragma thumb on
asm void SVC_CpuSet(const void *srcp, void *destp, u32 dmaCntData) {
    swi 0xb
    bx lr
}
