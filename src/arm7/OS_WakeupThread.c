// decomp: module=arm7 addr=0x022c52c8 name=OS_WakeupThread
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"

extern unsigned int OS_DisableInterrupts(void);
extern unsigned int OS_RestoreInterrupts(unsigned int state);
extern void OSi_RescheduleThread(void);

void OS_WakeupThread(OSThreadQueue *queue)
{
    unsigned int enable = OS_DisableInterrupts();

    if (queue->head) {
        while (queue->head) {
            /* Unlink the head thread from the queue. */
            OSThread *thread = queue->head;
            if (thread) {
                OSThread *next = thread->linkNext;
                queue->head = next;
                if (next) {
                    next->linkPrev = 0;
                } else {
                    queue->tail = 0;
                    thread->queue = 0;
                }
            }
            thread->state = OS_THREAD_STATE_READY;
            thread->queue = 0;
            thread->linkNext = 0;
            thread->linkPrev = 0;
        }
        queue->tail = 0;
        queue->head = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(enable);
}
