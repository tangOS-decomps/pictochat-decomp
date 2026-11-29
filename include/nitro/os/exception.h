#ifndef NITRO_OS_EXCEPTION_H
#define NITRO_OS_EXCEPTION_H

// NitroSDK os/exception: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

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
