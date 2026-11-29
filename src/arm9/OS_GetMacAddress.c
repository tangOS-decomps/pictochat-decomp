// decomp: module=unk_autoload_0 addr=0x02332188 name=OS_GetMacAddress
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/system.h"

#pragma thumb on

// This console's wireless MAC address, as the firmware leaves it in main RAM.
extern unsigned char G_02fffcf4[6];

void OS_GetMacAddress(unsigned char *macAddress)
{
    MI_CpuCopy8(G_02fffcf4, macAddress, 6);
}

