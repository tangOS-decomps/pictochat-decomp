// decomp: module=arm7 addr=0x022c52c8 name=OS_WakeupThread
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_WakeupThread(OSThreadQueue *queue)
{
    unsigned int enable = OS_DisableInterrupts();

    if (queue->head) {
        while (queue->head) {
            /* Unlink the head thread from the queue. */
            OSThread *thread = queue->head;
            if (thread) {
                OSThread *next = thread->link.next;
                queue->head = next;
                if (next) {
                    next->link.prev = 0;
                } else {
                    queue->tail = 0;
                    thread->queue = 0;
                }
            }
            thread->state = OS_THREAD_STATE_READY;
            thread->queue = 0;
            thread->link.next = 0;
            thread->link.prev = 0;
        }
        queue->tail = 0;
        queue->head = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enable);
}
