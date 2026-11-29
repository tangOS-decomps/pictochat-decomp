// decomp: module=arm7 addr=0x022c573c name=OS_ReceiveMessage
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_SleepThread(OSThreadQueue *queue);
extern void OS_WakeupThread(OSThreadQueue *queue);

int OS_ReceiveMessage(OSMessageQueue *mq, OSMessage *msg, int flags)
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
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    OS_WakeupThread(&mq->queueSend);
    OS_RestoreInterrupts(enabled);
    return 1;
}
