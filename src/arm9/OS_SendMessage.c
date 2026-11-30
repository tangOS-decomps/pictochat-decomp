// decomp: module=unk_autoload_0 addr=0x02331244 name=OS_SendMessage
#include "include/os_message.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/message.h"
#include "include/nitro/os/thread.h"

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
