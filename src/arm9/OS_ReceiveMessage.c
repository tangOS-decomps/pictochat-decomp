// decomp: module=unk_autoload_0 addr=0x023312a0 name=OS_ReceiveMessage
#include "include/os_message.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/message.h"
#include "include/nitro/os/thread.h"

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
