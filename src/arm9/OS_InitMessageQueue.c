// decomp: module=unk_autoload_0 addr=0x02331230 name=OS_InitMessageQueue
#include "include/os_message.h"
#include "include/nitro/os/message.h"

void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount)
{
    mq->queueSend.head = mq->queueSend.tail = NULL;
    mq->queueReceive.head = mq->queueReceive.tail = NULL;
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
    mq->firstIndex = 0;
    mq->usedCount = 0;
}
