// decomp: module=unk_autoload_0 addr=0x02331218 name=OS_IsRunOnDebugger
#include "include/os_console.h"
#include "include/nitro/os/system.h"

int OS_IsRunOnDebugger(void)
{
    return (OS_GetConsoleType() & OS_CONSOLE_ISDEBUGGER) ? 1 : 0;
}
