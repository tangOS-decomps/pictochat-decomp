// flags: -O4,s -noThumb
#include "include/nitro/os/message.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, int msgCount)
{
    mq->queueSend.head = mq->queueSend.tail = 0;
    mq->queueReceive.head = mq->queueReceive.tail = 0;
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
    mq->firstIndex = 0;
    mq->usedCount = 0;
}

// Posts one message into a ring-buffer queue under an interrupts-off critical
// section.  When the ring is full it either gives up (returning 0) or blocks
// on the scheduler helper, depending on bit 0 of `flags`.  The slot index is
// the signed modulo (head + count) % capacity, which is why r1 (the remainder
// half of the _s32_div_f result) survives the call.

int OS_SendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags)
{
    u32 state = OS_DisableInterrupts();
    s32 blocking = flags & OS_MESSAGE_BLOCK;

    while (mq->msgCount <= mq->usedCount) {
        if (blocking == 0) {
            OS_RestoreInterrupts(state);
            return FALSE;
        }
        OS_SleepThread(&mq->queueSend);
    }

    mq->msgArray[(mq->firstIndex + mq->usedCount) % mq->msgCount] = msg;
    mq->usedCount++;
    OS_WakeupThread(&mq->queueReceive);
    OS_RestoreInterrupts(state);
    return TRUE;
}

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
