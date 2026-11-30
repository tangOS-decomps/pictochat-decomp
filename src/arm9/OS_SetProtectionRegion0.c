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

#pragma thumb on
