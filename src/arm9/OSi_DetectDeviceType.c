// decomp: module=unk_autoload_0 addr=0x02331204 name=OSi_DetectDeviceType
#include "include/os_console.h"
#include "include/nitro/os/system.h"

u32 OSi_DetectDeviceType(void)
{
    return G_0233a140[OS_GetBootType()];
}
