// decomp: module=arm7 addr=0x022d540c name=WMSP_PutSendQueue
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Allocates a send entry off the status block's free list, fills it in from the
// caller's parameters and appends it to the ready queue of its priority, all
// under the send-queue mutex. Returns WM_ERRCODE_INVALID_PARAM (6) for a bad
// length, 0xa when the free list is empty and WM_ERRCODE_OPERATING (2) once
// the entry is queued.

extern void FUN_037ca044(OSMutex *mutex);
extern void FUN_037ca0c8(OSMutex *mutex);

int WMSP_PutSendQueue(u32 childBitmap, int priority, u16 port, u32 destBitmap,
                      const u16 *sendData, u16 sendDataSize, WMCallbackFunc callback, void *arg)
{
    WMPortSendQueueData *entries;
    WMPortSendQueue *q;
    WMPortSendQueueData *e;
    u16 slot;
    WMStatus *status;

    status = wmspW.status;
    q = &status->readyQueue[priority];
    entries = status->sendQueueData;

    if (sendDataSize == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if ((int)sendDataSize + ((port & 8) ? 2 : 0) > 0x204) {
        return WM_ERRCODE_INVALID_PARAM;
    }

    FUN_037ca044(&status->sendQueueMutex);
    slot = status->sendQueueFreeList.head;
    if (slot == WM_SEND_QUEUE_END) {
        FUN_037ca0c8(&status->sendQueueMutex);
        return 0xa;
    }

    e = &entries[slot];
    status->sendQueueFreeList.head = entries[slot].next;
    if (status->sendQueueFreeList.tail == slot) {
        status->sendQueueFreeList.tail = WM_SEND_QUEUE_END;
    }

    e->port = port;
    e->destBitmap = destBitmap;
    e->restBitmap = destBitmap & childBitmap;
    e->sentBitmap = 0;
    e->sendingBitmap = 0;
    e->data = sendData;
    e->size = sendDataSize;
    e->callback = callback;
    e->arg = arg;
    e->next = WM_SEND_QUEUE_END;
    e->seqNo = 0xffff;
    e->retryCount = status->mp_current_defaultRetryCount;

    if (q->tail == WM_SEND_QUEUE_END) {
        q->head = slot;
    } else {
        entries[q->tail].next = slot;
    }
    q->tail = slot;

    FUN_037ca0c8(&status->sendQueueMutex);
    return WM_ERRCODE_OPERATING;
}
