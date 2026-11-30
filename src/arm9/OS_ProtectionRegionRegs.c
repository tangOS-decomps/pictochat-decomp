// NitroSDK os_protectionRegion.c: one setter and one getter per MPU region
// (CP15 register c6, c0..c7). OS_SetProtectionRegionParam dispatches to the
// setters through OSi_SetPRParamTable.
#include "include/os_protection_region.h"

#pragma thumb off

asm void OS_SetProtectionRegion0(u32 param)
{
    mcr p15, 0, r0, c6, c0, 0
    bx lr
}

asm void OS_SetProtectionRegion1(u32 param)
{
    mcr p15, 0, r0, c6, c1, 0
    bx lr
}

asm void OS_SetProtectionRegion2(u32 param)
{
    mcr p15, 0, r0, c6, c2, 0
    bx lr
}

asm void OS_SetProtectionRegion3(u32 param)
{
    mcr p15, 0, r0, c6, c3, 0
    bx lr
}

asm void OS_SetProtectionRegion4(u32 param)
{
    mcr p15, 0, r0, c6, c4, 0
    bx lr
}

asm void OS_SetProtectionRegion5(u32 param)
{
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}

asm void OS_SetProtectionRegion6(u32 param)
{
    mcr p15, 0, r0, c6, c6, 0
    bx lr
}

asm void OS_SetProtectionRegion7(u32 param)
{
    mcr p15, 0, r0, c6, c7, 0
    bx lr
}

asm u32 OS_GetProtectionRegion0(void)
{
    mrc p15, 0, r0, c6, c0, 0
    bx lr
}

asm u32 OS_GetProtectionRegion1(void)
{
    mrc p15, 0, r0, c6, c1, 0
    bx lr
}

asm u32 OS_GetProtectionRegion2(void)
{
    mrc p15, 0, r0, c6, c2, 0
    bx lr
}

asm u32 OS_GetProtectionRegion3(void)
{
    mrc p15, 0, r0, c6, c3, 0
    bx lr
}

asm u32 OS_GetProtectionRegion4(void)
{
    mrc p15, 0, r0, c6, c4, 0
    bx lr
}

asm u32 OS_GetProtectionRegion5(void)
{
    mrc p15, 0, r0, c6, c5, 0
    bx lr
}

asm u32 OS_GetProtectionRegion6(void)
{
    mrc p15, 0, r0, c6, c6, 0
    bx lr
}

asm u32 OS_GetProtectionRegion7(void)
{
    mrc p15, 0, r0, c6, c7, 0
    bx lr
}

#pragma thumb on

