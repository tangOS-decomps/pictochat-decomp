// decomp: module=unk_autoload_0 addr=0x02330f6c name=OS_WakeupThread
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_WakeupThread(OSThreadQueue *queue)
{
    u32 enabled = OS_DisableInterrupts();

    if (queue->head) {
        while (queue->head) {
            OSThread *thread = OSi_RemoveLinkFromQueue(queue);
            thread->state = OS_THREAD_STATE_READY;
            thread->queue = NULL;
            thread->link.prev = thread->link.next = NULL;
        }
        queue->tail = NULL;
        queue->head = NULL;
        OSi_RescheduleThread();
    }

    (void)OS_RestoreInterrupts(enabled);
}
