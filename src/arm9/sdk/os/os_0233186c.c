// flags: -O4,p -noThumb
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"

#pragma push
#pragma thumb off

asm void OS_SetProtectionRegion3(u32 param)
{
    mcr p15, 0, r0, c6, c3, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm void OS_SetProtectionRegion4(u32 param)
{
    mcr p15, 0, r0, c6, c4, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm void OS_SetProtectionRegion5(u32 param)
{
    mcr p15, 0, r0, c6, c5, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm void OS_SetProtectionRegion6(u32 param)
{
    mcr p15, 0, r0, c6, c6, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm void OS_SetProtectionRegion7(u32 param)
{
    mcr p15, 0, r0, c6, c7, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion0(void)
{
    mrc p15, 0, r0, c6, c0, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion1(void)
{
    mrc p15, 0, r0, c6, c1, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion2(void)
{
    mrc p15, 0, r0, c6, c2, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion3(void)
{
    mrc p15, 0, r0, c6, c3, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion4(void)
{
    mrc p15, 0, r0, c6, c4, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion5(void)
{
    mrc p15, 0, r0, c6, c5, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion6(void)
{
    mrc p15, 0, r0, c6, c6, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm u32 OS_GetProtectionRegion7(void)
{
    mrc p15, 0, r0, c6, c7, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

// Sets and enables a region. sizeDef is the CP15 size field; the base is cut
// down to the region's size alignment.
void OS_SetProtectionRegionEx(int regionNo, u32 address, u32 sizeDef)
{
    u32 start = address & (HW_C6_PR_4KB_BASE_MASK << ((sizeDef - HW_C6_PR_SIZE_4KB) >> 1));
    OS_SetProtectionRegionParam(regionNo, sizeDef | start | HW_C6_PR_ENABLE);
}

#pragma thumb on
#pragma pop
