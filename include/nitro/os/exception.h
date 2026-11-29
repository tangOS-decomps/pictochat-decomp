#ifndef NITRO_OS_EXCEPTION_H
#define NITRO_OS_EXCEPTION_H

// NitroSDK os_exception: the exception vector and the user exception handler.

#include "include/nds/types.h"
#include "include/os_exception.h"

#ifdef __cplusplus
extern "C" {
#endif

void OS_EnableUserExceptionHandlerOnDebugger(void);
void OS_InitException(void);
void OS_SetUserExceptionHandler(OSExceptionHandler handler, void *arg);
void OSi_DebuggerExceptionHandler(void);
void OSi_ExceptionHandler(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_EXCEPTION_H
