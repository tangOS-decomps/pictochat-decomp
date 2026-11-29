//cpp
// decomp: module=unk_autoload_0 addr=0x02331a3c name=OS_EnableUserExceptionHandlerOnDebugger
#include "include/os_exception.h"

extern "C" void OSi_DebuggerExceptionHandler(void);

// With a debugger attached, routes exceptions through the SDK handler first
// so the user handler still runs.
extern "C" void OS_EnableUserExceptionHandlerOnDebugger(void)
{
    if (OSi_DebuggerHandler)
        HW_EXCP_VECTOR_MAIN = (u32)OSi_DebuggerExceptionHandler;
}
