// decomp: module=unk_autoload_0 addr=0x02331a58 name=OS_SetUserExceptionHandler
#include "include/os_exception.h"
#include "include/nitro/os/exception.h"

void OS_SetUserExceptionHandler(OSExceptionHandler handler, void *arg)
{
    OSi_UserExceptionHandler = handler;
    OSi_UserExceptionHandlerArg = arg;
}
