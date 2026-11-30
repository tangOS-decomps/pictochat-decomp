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

typedef void (*OSExceptionHandler)(u32 context, void *arg);

// Exception vector slot in main RAM and its mirror below 0x02800000.
#define HW_EXCP_VECTOR_MAIN (*(u32 *)0x02fffd9c)
#define HW_EXCP_VECTOR_BUF_MASK 0xff7fffff

// A debugger installs its handler somewhere in 0x02600000-0x027fffff.
#define OSi_DEBUGGER_HANDLER_LO 0x02600000
#define OSi_DEBUGGER_HANDLER_HI 0x02800000

// File-local data of os_exception.c, addressed from its start.
typedef struct OSExceptionStatics {
    u32 debuggerHandler;            // 0x00
    void *userExceptionHandlerArg;  // 0x04
    OSExceptionHandler userExceptionHandler;    // 0x08
} OSExceptionStatics;

extern OSExceptionStatics G_023c0a40;
#define OSi_DebuggerHandler G_023c0a40.debuggerHandler
#define OSi_UserExceptionHandlerArg G_023c0a40.userExceptionHandlerArg
#define OSi_UserExceptionHandler G_023c0a40.userExceptionHandler
// The same fields under their own addresses: the asm in OSi_DisplayExContext
// loads each through its own pool word.
extern u8 G_023c0a44[];         // &G_023c0a40.userExceptionHandlerArg
extern u8 G_023c0a48[];         // &G_023c0a40.userExceptionHandler
// os_exception.c's exp_context (OSiExContext): saved by OSi_SetExContext,
// passed to the user handler by OSi_DisplayExContext.
extern u8 G_023c0a6c[];

// ARM entry points with no symbols.txt rows yet.


#ifdef __cplusplus
}
#endif

#endif // OS_EXCEPTION_H
