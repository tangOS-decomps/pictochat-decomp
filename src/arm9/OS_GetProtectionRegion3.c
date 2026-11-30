#include "include/os_protection_region.h"

#pragma thumb off

asm u32 OS_GetProtectionRegion3(void)
{
    mrc p15, 0, r0, c6, c3, 0
    bx lr
}

#pragma thumb on
