// decomp: module=arm7 addr=0x022c5688 name=OS_InitMessageQueue
// flags: -O4,s -noThumb

#include "include/os_thread_arm7.h"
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
