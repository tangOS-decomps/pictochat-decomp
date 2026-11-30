// flags: -O4,p -noThumb
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"

void OS_SetDPermissionsForProtectionRegion(unsigned int clear_mask, unsigned int set_mask) {
    unsigned int v;
    asm { mrc p15,0,v,c5,c0,2 }
    asm { bic v,v,clear_mask }
    asm { orr v,v,set_mask }
    asm { mcr p15,0,v,c5,c0,2 }
}

// Sets the given bits in CP15 c3,c0,0 - the domain access control register.
// See OS_EnableICacheForProtectionRegion.

void OS_EnableWriteBufferForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c3,c0,0 }
    asm { orr v,v,mask }
    asm { mcr p15,0,v,c3,c0,0 }
}

// Clears the given bits in CP15 c3,c0,0. See OS_EnableICacheForProtectionRegion.

void OS_DisableWriteBufferForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c3,c0,0 }
    asm { bic v,v,mask }
    asm { mcr p15,0,v,c3,c0,0 }
}

#pragma push
#pragma thumb off

void OS_SetProtectionRegionParam(int regionNo, u32 param)
{
    OSi_SetPRParamTable[regionNo](param);
}

#pragma thumb on
#pragma pop

#pragma push
// NitroSDK os_protectionRegion.c: one setter and one getter per MPU region
// (CP15 register c6, c0..c7). OS_SetProtectionRegionParam dispatches to the
// setters through OSi_SetPRParamTable.

#pragma thumb off

asm void OS_SetProtectionRegion0(u32 param)
{
    mcr p15, 0, r0, c6, c0, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm void OS_SetProtectionRegion1(u32 param)
{
    mcr p15, 0, r0, c6, c1, 0
    bx lr
}

#pragma thumb on
#pragma pop

#pragma push
#pragma thumb off

asm void OS_SetProtectionRegion2(u32 param)
{
    mcr p15, 0, r0, c6, c2, 0
    bx lr
}

#pragma thumb on
#pragma pop
