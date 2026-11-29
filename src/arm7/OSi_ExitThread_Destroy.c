// decomp: module=arm7 addr=0x022c5204 name=OSi_ExitThread_Destroy
// flags: -O4,s -noThumb

// Unlinks the current thread from every list and wait queue, marks it terminated,
// wakes its joiners and switches away for good.

#include "include/os_thread_arm7.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

void OSi_ExitThread_Destroy(void)
{
    OSThread *thread = *G_03804f68.currentThreadPtr;
    int e;

    (void)OS_DisableScheduler();
    OSi_UnlockAllMutex(thread);
    if (thread->queue != 0)
        (void)OSi_RemoveSpecifiedLinkFromQueue(thread->queue, thread);
    OSi_RemoveThreadFromList(thread);
    thread->state = 2;
    OS_WakeupThread(&thread->joinQueue);
    (void)OS_EnableScheduler();
    e = OS_DisableInterrupts();
    OSi_RescheduleThread();
    OS_RestoreInterrupts(e);
    OS_Terminate();
}
