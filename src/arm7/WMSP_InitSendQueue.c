// decomp: module=arm7 addr=0x022d43b8 name=WMSP_InitSendQueue
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Resets the 32-entry send queue: clears every entry, chains them all into
// the free list (entry i -> i+1, the last -> 0xffff) and empties the four
// send and four ready queues. Runs under sendQueueMutex.
void WMSP_InitSendQueue(void)
{
    WMStatus *status = wmspW.status;
    u16 i;
    u16 j;

    FUN_037ca044(&status->sendQueueMutex);
    FUN_037cb774(0, status->sendQueueData, sizeof(status->sendQueueData));

    i = 0;
    do {
        u16 n = i + 1;
        status->sendQueueData[i].next = n;
        i = n;
    } while (i < WM_SEND_QUEUE_NUM - 1);

    status->sendQueueData[i].next = 0xffff;
    status->sendQueueFreeList.head = 0;
    status->sendQueueFreeList.tail = i;

    j = 0;
    do {
        status->readyQueue[j].head = 0xffff;
        status->readyQueue[j].tail = 0xffff;
        status->sendQueue[j].head = 0xffff;
        status->sendQueue[j].tail = 0xffff;
        j = j + 1;
    } while (j < WM_PRIORITY_LEVEL);

    FUN_037ca0c8(&status->sendQueueMutex);
}
