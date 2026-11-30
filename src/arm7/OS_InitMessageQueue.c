// flags: -O4,s -noThumb

#include "include/nitro/os/message.h"

void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, int msgCount)
{
    mq->queueSend.head = mq->queueSend.tail = 0;
    mq->queueReceive.head = mq->queueReceive.tail = 0;
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
    mq->firstIndex = 0;
    mq->usedCount = 0;
}
