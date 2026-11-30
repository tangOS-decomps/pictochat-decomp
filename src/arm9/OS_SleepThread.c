// decomp: module=unk_autoload_0 addr=0x02330f38 name=OS_SleepThread
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_SleepThread(OSThreadQueue *queue)
{
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = *OSi_CurrentThreadPtr;

    if (queue) {
        currentThread->queue = queue;
        OSi_InsertLinkToQueue(queue, currentThread);
    }
    currentThread->state = OS_THREAD_STATE_WAITING;
    OSi_RescheduleThread();

    (void)OS_RestoreInterrupts(enabled);
}
