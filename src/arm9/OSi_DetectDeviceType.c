#include "include/os_console.h"
#include "include/nitro/os/system.h"

u32 OSi_DetectDeviceType(void)
{
    return G_0233a140[OS_GetBootType()];
}
