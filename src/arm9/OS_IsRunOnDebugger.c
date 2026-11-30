#include "include/os_console.h"
#include "include/nitro/os/system.h"

int OS_IsRunOnDebugger(void)
{
    return (OS_GetConsoleType() & OS_CONSOLE_ISDEBUGGER) ? 1 : 0;
}
