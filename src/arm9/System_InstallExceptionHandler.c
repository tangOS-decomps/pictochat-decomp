// decomp: module=unk_autoload_0 addr=0x02322d8c name=System_InstallExceptionHandler
#include "include/game_common.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/exception.h"

#pragma optimize_for_size on

/* Empty handler that sits just before this function (0x02322d88). */
extern void System_ExceptionHandler(u32 context, void *arg);

void System_InstallExceptionHandler(void)
{
    OS_EnableUserExceptionHandlerOnDebugger();
    OS_SetUserExceptionHandler(System_ExceptionHandler, NULL);
    DC_FlushAll();
    DC_WaitWriteBufferEmpty();
}
