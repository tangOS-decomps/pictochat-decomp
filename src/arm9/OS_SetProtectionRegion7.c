#include "include/os_protection_region.h"

#pragma thumb off

asm void OS_SetProtectionRegion7(u32 param)
{
    mcr p15, 0, r0, c6, c7, 0
    bx lr
}

#pragma thumb on
