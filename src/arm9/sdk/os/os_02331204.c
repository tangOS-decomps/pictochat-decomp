// flags: -O4,p
#include "include/os_console.h"
#include "include/nitro/os/system.h"

u32 OSi_DetectDeviceType(void)
{
    return G_0233a140[OS_GetBootType()];
}

int OS_IsRunOnDebugger(void)
{
    return (OS_GetConsoleType() & OS_CONSOLE_ISDEBUGGER) ? 1 : 0;
}
