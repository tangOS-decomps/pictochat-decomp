// decomp: module=arm7 addr=0x022c57d8 name=OS_ReadMessage
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/message.h"
#include "include/nitro/os/thread.h"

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
