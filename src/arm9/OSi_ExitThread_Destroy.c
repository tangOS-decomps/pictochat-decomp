// decomp: module=unk_autoload_0 addr=0x02330ef4 name=OSi_ExitThread_Destroy
#include "include/os_thread.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

void OSi_ExitThread_Destroy(void)
{
    OSThread *currentThread = *OSi_CurrentThreadPtr;

    (void)OS_DisableScheduler();
    OSi_UnlockAllMutex(currentThread);

    if (currentThread->queue)
        (void)OSi_RemoveSpecifiedLinkFromQueue(currentThread->queue, currentThread);
    OSi_RemoveThreadFromList(currentThread);

    currentThread->state = OS_THREAD_STATE_TERMINATED;
    OS_WakeupThread(&currentThread->joinQueue);

    (void)OS_EnableScheduler();
    OS_RescheduleThread();
    OSi_TerminateAfterExitHook();
}
