#include "include/os_protection_region.h"

#pragma thumb off

asm void OS_SetProtectionRegion3(u32 param)
{
    mcr p15, 0, r0, c6, c3, 0
    bx lr
}

#pragma thumb on
