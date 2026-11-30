// decomp: module=arm7 addr=0x022c56b0 name=OS_SendMessage
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/message.h"
#include "include/nitro/os/thread.h"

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
