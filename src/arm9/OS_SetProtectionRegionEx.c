// decomp: module=unk_autoload_0 addr=0x023318d4 name=OS_SetProtectionRegionEx
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"

#pragma thumb off

// Sets and enables a region. sizeDef is the CP15 size field; the base is cut
// down to the region's size alignment.
void OS_SetProtectionRegionEx(int regionNo, u32 address, u32 sizeDef)
{
    u32 start = address & (HW_C6_PR_4KB_BASE_MASK << ((sizeDef - HW_C6_PR_SIZE_4KB) >> 1));
    OS_SetProtectionRegionParam(regionNo, sizeDef | start | HW_C6_PR_ENABLE);
}

#pragma thumb on
