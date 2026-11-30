#include "include/os_protection_region.h"

#pragma thumb off

asm u32 OS_GetProtectionRegion0(void)
{
    mrc p15, 0, r0, c6, c0, 0
    bx lr
}

#pragma thumb on
