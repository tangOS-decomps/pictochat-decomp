// decomp: module=unk_autoload_0 addr=0x02331308 name=OS_JamMessage
#include "include/os_message.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/message.h"
#include "include/nitro/os/thread.h"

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
