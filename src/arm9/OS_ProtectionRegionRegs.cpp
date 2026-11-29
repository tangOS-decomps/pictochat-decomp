//cpp
// NitroSDK os_protectionRegion.c: one setter and one getter per MPU region
// (CP15 register c6, c0..c7). OS_SetProtectionRegionParam dispatches to the
// setters through OSi_SetPRParamTable.
#include "include/os_protection_region.h"

extern "C" {

#pragma thumb off

// decomp: module=unk_autoload_0 addr=0x02331854 name=OS_SetProtectionRegion0
asm void OS_SetProtectionRegion0(u32 param)
{
    mcr p15, 0, r0, c6, c0, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x0233185c name=OS_SetProtectionRegion1
asm void OS_SetProtectionRegion1(u32 param)
{
    mcr p15, 0, r0, c6, c1, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x02331864 name=OS_SetProtectionRegion2
asm void OS_SetProtectionRegion2(u32 param)
{
    mcr p15, 0, r0, c6, c2, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x0233186c name=OS_SetProtectionRegion3
asm void OS_SetProtectionRegion3(u32 param)
{
    mcr p15, 0, r0, c6, c3, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x02331874 name=OS_SetProtectionRegion4
asm void OS_SetProtectionRegion4(u32 param)
{
    mcr p15, 0, r0, c6, c4, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x0233187c name=OS_SetProtectionRegion5
asm void OS_SetProtectionRegion5(u32 param)
{
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x02331884 name=OS_SetProtectionRegion6
asm void OS_SetProtectionRegion6(u32 param)
{
    mcr p15, 0, r0, c6, c6, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x0233188c name=OS_SetProtectionRegion7
asm void OS_SetProtectionRegion7(u32 param)
{
    mcr p15, 0, r0, c6, c7, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x02331894 name=OS_GetProtectionRegion0
asm u32 OS_GetProtectionRegion0(void)
{
    mrc p15, 0, r0, c6, c0, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x0233189c name=OS_GetProtectionRegion1
asm u32 OS_GetProtectionRegion1(void)
{
    mrc p15, 0, r0, c6, c1, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x023318a4 name=OS_GetProtectionRegion2
asm u32 OS_GetProtectionRegion2(void)
{
    mrc p15, 0, r0, c6, c2, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x023318ac name=OS_GetProtectionRegion3
asm u32 OS_GetProtectionRegion3(void)
{
    mrc p15, 0, r0, c6, c3, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x023318b4 name=OS_GetProtectionRegion4
asm u32 OS_GetProtectionRegion4(void)
{
    mrc p15, 0, r0, c6, c4, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x023318bc name=OS_GetProtectionRegion5
asm u32 OS_GetProtectionRegion5(void)
{
    mrc p15, 0, r0, c6, c5, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x023318c4 name=OS_GetProtectionRegion6
asm u32 OS_GetProtectionRegion6(void)
{
    mrc p15, 0, r0, c6, c6, 0
    bx lr
}

// decomp: module=unk_autoload_0 addr=0x023318cc name=OS_GetProtectionRegion7
asm u32 OS_GetProtectionRegion7(void)
{
    mrc p15, 0, r0, c6, c7, 0
    bx lr
}

#pragma thumb on

}
