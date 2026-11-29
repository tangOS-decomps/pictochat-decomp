// decomp: module=unk_autoload_0 addr=0x02322d8c name=System_InstallExceptionHandler
#include "include/game_common.h"

#pragma optimize_for_size on

extern void OS_EnableUserExceptionHandlerOnDebugger(void);
extern void OS_SetUserExceptionHandler(void (*handler)(u32 context, void *arg), void *arg);
extern void DC_FlushAll(void);
extern void DC_WaitWriteBufferEmpty(void);

/* Empty handler that sits just before this function (0x02322d88). */
extern void System_ExceptionHandler(u32 context, void *arg);

void System_InstallExceptionHandler(void)
{
    OS_EnableUserExceptionHandlerOnDebugger();
    OS_SetUserExceptionHandler(System_ExceptionHandler, NULL);
    DC_FlushAll();
    DC_WaitWriteBufferEmpty();
}
