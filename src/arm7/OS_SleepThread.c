// decomp: module=arm7 addr=0x022c5274 name=OS_SleepThread
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_SleepThread(OSThreadQueue *queue)
{
    u32 state = OS_DisableInterrupts();
    OSThread *cur = *OSi_CurrentThreadPtr;
    if (queue != NULL) {
        cur->queue = queue;
        OSi_InsertLinkToQueue(queue, cur);
    }
    cur->state = OS_THREAD_STATE_WAITING;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}
