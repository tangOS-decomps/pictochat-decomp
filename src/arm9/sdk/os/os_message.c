// flags: -O4,p
#include "include/os_message.h"
#include "include/nitro/os/message.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount)
{
    mq->queueSend.head = mq->queueSend.tail = NULL;
    mq->queueReceive.head = mq->queueReceive.tail = NULL;
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
    mq->firstIndex = 0;
    mq->usedCount = 0;
}

int OS_SendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags)
{
    u32 enabled = OS_DisableInterrupts();
    s32 lastIndex;

    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            (void)OS_RestoreInterrupts(enabled);
            return 0;
        }
        OS_SleepThread(&mq->queueSend);
    }

    lastIndex = (mq->firstIndex + mq->usedCount) % mq->msgCount;
    mq->msgArray[lastIndex] = msg;
    mq->usedCount++;

    OS_WakeupThread(&mq->queueReceive);
    (void)OS_RestoreInterrupts(enabled);
    return 1;
}

int OS_ReceiveMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags)
{
    u32 enabled = OS_DisableInterrupts();

    while (mq->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            (void)OS_RestoreInterrupts(enabled);
            return 0;
        }
        OS_SleepThread(&mq->queueReceive);
    }

    if (msg != NULL)
        *msg = mq->msgArray[mq->firstIndex];
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;

    OS_WakeupThread(&mq->queueSend);
    (void)OS_RestoreInterrupts(enabled);
    return 1;
}

// Like OS_SendMessage, but puts the message at the front of the queue.
int OS_JamMessage(OSMessageQueue *mq, OSMessage msg, s32 flags)
{
    u32 enabled = OS_DisableInterrupts();

    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            (void)OS_RestoreInterrupts(enabled);
            return 0;
        }
        OS_SleepThread(&mq->queueSend);
    }

    mq->firstIndex = (mq->firstIndex + mq->msgCount - 1) % mq->msgCount;
    mq->msgArray[mq->firstIndex] = msg;
    mq->usedCount++;

    OS_WakeupThread(&mq->queueReceive);
    (void)OS_RestoreInterrupts(enabled);
    return 1;
}
