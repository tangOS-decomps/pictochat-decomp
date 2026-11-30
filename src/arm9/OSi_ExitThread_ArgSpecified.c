// decomp: module=unk_autoload_0 addr=0x02330e90 name=OSi_ExitThread_ArgSpecified
#include "include/os_thread.h"
#include "include/nitro/os/context.h"
#include "include/nitro/os/thread.h"

// Ends the thread. With a destructor stack set up, the thread is restarted
// on that stack inside OSi_ExitThread so its destructor can run there.
void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg)
{
    if (OSi_StackForDestructor) {
        OS_InitContext(&thread->context, OSi_ExitThread, OSi_StackForDestructor);
        thread->context.r[0] = (u32)arg;
        thread->context.cpsr |= HW_PSR_IRQ_DISABLE;
        thread->state = OS_THREAD_STATE_READY;
        OS_LoadContext(&thread->context);
    } else {
        OSi_ExitThread(arg);
    }
}
