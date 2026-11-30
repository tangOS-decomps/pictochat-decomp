#include "include/os_protection_region.h"

#pragma thumb off

asm void OS_SetProtectionRegion5(u32 param)
{
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}

#pragma thumb on
