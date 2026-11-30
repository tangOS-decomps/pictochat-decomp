// decomp: module=unk_autoload_0 addr=0x023311d8 name=OS_GetConsoleType
#include "include/os_console.h"
#include "include/nitro/os/system.h"

u32 OS_GetConsoleType(void)
{
    if (OSi_ConsoleTypeCache == OSi_CONSOLE_NOT_DETECT) {
        OSi_ConsoleTypeCache = OS_CONSOLE_NITRO | OS_CONSOLE_SIZE_4MB;
        OSi_ConsoleTypeCache |= OSi_DetectDeviceType();
    }
    return OSi_ConsoleTypeCache;
}
