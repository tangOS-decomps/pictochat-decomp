// decomp: module=arm7 addr=0x022c5164 name=OSi_ExitThread_ArgSpecified
// flags: -O4,s -noThumb

// With a destructor stack set up, restarts the thread on that stack inside OSi_ExitThread
// (irqs masked in the saved cpsr). Without one it calls OSi_ExitThread directly.

#include "include/nitro/os/context.h"
#include "include/nitro/os/thread.h"

extern void FUN_037fcc54(void *arg);

void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg)
{
    if (OSi_StackForDestructor != 0) {
        OS_InitContext(&thread->context, FUN_037fcc54, OSi_StackForDestructor);
        thread->context.r[0] = (unsigned int)arg;
        thread->context.cpsr |= 0x80;
        thread->state = OS_THREAD_STATE_READY;
        OS_LoadContext(&thread->context);
    } else {
        OSi_ExitThread(arg);
    }
}
