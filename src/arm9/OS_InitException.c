// decomp: module=unk_autoload_0 addr=0x023318fc name=OS_InitException
#include "include/os_exception.h"
#include "include/nitro/os/exception.h"

void OS_InitException(void)
{
    u32 vector = HW_EXCP_VECTOR_MAIN;

    // Keep a debugger's handler if it has hooked the vector already.
    if (vector < OSi_DEBUGGER_HANDLER_LO || vector >= OSi_DEBUGGER_HANDLER_HI)
        vector = 0;
    OSi_DebuggerHandler = vector;

    if (!OSi_DebuggerHandler) {
        u32 *vectorSlot = &HW_EXCP_VECTOR_MAIN;
        *vectorSlot = (u32)OSi_ExceptionHandler;
        *(u32 *)((u32)vectorSlot & HW_EXCP_VECTOR_BUF_MASK) = (u32)OSi_ExceptionHandler;
    }
    OSi_UserExceptionHandler = NULL;
}
