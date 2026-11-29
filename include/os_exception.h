#ifndef OS_EXCEPTION_H
#define OS_EXCEPTION_H

// NitroSDK os_exception.c: the exception vector hook, shared with a debugger
// when one is present.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL 0
#endif

typedef void (*OSExceptionHandler)(u32 context, u32 arg);

// Exception vector slot in main RAM and its mirror below 0x02800000.
#define HW_EXCP_VECTOR_MAIN (*(u32 *)0x02fffd9c)
#define HW_EXCP_VECTOR_BUF_MASK 0xff7fffff

// A debugger installs its handler somewhere in 0x02600000-0x027fffff.
#define OSi_DEBUGGER_HANDLER_LO 0x02600000
#define OSi_DEBUGGER_HANDLER_HI 0x02800000

// File-local data of os_exception.c, addressed from its start.
typedef struct OSExceptionStatics {
    u32 debuggerHandler;            // 0x00
    u32 userExceptionHandlerArg;    // 0x04
    OSExceptionHandler userExceptionHandler;    // 0x08
} OSExceptionStatics;

extern OSExceptionStatics G_023c0a40;
#define OSi_DebuggerHandler G_023c0a40.debuggerHandler
#define OSi_UserExceptionHandlerArg G_023c0a40.userExceptionHandlerArg
#define OSi_UserExceptionHandler G_023c0a40.userExceptionHandler

// ARM entry points with no symbols.txt rows yet.
void OSi_DebuggerExceptionHandler(void);    // OSi_ExceptionHandler (debugger-aware entry)
void OSi_ExceptionHandler(void);    // OSi_ExceptionHandler

void OS_InitException(void);
void OS_EnableUserExceptionHandlerOnDebugger(void);
void OS_SetUserExceptionHandler(OSExceptionHandler handler, u32 arg);

#ifdef __cplusplus
}
#endif

#endif // OS_EXCEPTION_H
