// decomp: module=unk_autoload_0 addr=0x02331838 name=OS_SetProtectionRegionParam
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"

#pragma thumb off

void OS_SetProtectionRegionParam(int regionNo, u32 param)
{
    OSi_SetPRParamTable[regionNo](param);
}

#pragma thumb on
