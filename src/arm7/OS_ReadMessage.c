// decomp: module=arm7 addr=0x022c57d8 name=OS_ReadMessage
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_SleepThread(OSThreadQueue *queue);

/* Peeks at the oldest message without taking it off the queue. */
int OS_ReadMessage(OSMessageQueue *mq, OSMessage *msg, int flags)
{
    int enabled = OS_DisableInterrupts();
    int block = flags & OS_MESSAGE_BLOCK;

    while (mq->usedCount == 0) {
        if (!block) {
            OS_RestoreInterrupts(enabled);
            return 0;
        }
        OS_SleepThread(&mq->queueReceive);
    }

    if (msg != 0) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    OS_RestoreInterrupts(enabled);
    return 1;
}
