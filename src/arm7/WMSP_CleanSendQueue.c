// decomp: module=arm7 addr=0x022d5870 name=WMSP_CleanSendQueue
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Drops the AIDs in aidBitmap from every queued MP port send. An entry left
// with no destinations is finished: its PORT_SEND callback goes out and the
// entry returns to the free list. The ROM walks the ready queues twice.

extern WMPortSendCallback *func_037d14bc(void);
extern void func_037d1464(WMPortSendCallback *msg);
extern void FUN_037ca044(OSMutex *mutex);
extern void FUN_037ca0c8(OSMutex *mutex);

void WMSP_CleanSendQueue(u16 aidBitmap)
{
    u32 mask;
    WMPortSendQueueData *entries;
    int i;
    WMPortSendQueue *queue;
    WMPortSendQueueData *e;
    WMStatus *status;
    u16 idx;
    int j;
    WMPortSendQueue *queues;
    u16 *link;
    u16 prev;
    WMPortSendCallback *cb;
    u16 childSize;
    u16 parentSize;

    status = wmspW.status;
    entries = status->sendQueueData;
    mask = ~aidBitmap & status->child_bitmap;
    FUN_037ca044(&status->sendQueueMutex);
    queues = status->readyQueue;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            queue = &queues[i];
            link = &queue->head;
            prev = 0xffff;
            idx = queue->head;

            while (idx != 0xffff) {
                e = &entries[idx];

                e->restBitmap &= mask;
                e->sendingBitmap &= mask;
                if (e->restBitmap == 0) {
                    cb = func_037d14bc();
                    cb->apiid = 0x81;
                    cb->errcode = 0;
                    cb->state = 0x14;
                    cb->port = e->port;
                    cb->destBitmap = e->destBitmap;
                    cb->restBitmap = e->restBitmap;
                    cb->sentBitmap = e->sentBitmap;
                    cb->length = e->size;
                    cb->data = e->data;
                    cb->callback = e->callback;
                    cb->arg = e->arg;
                    cb->seqNo = e->seqNo;
                    parentSize = status->mp_parentSize;
                    childSize = status->mp_childSize;
                    cb->maxSendDataSize = (status->aid == 0) ? parentSize : childSize;
                    cb->maxRecvDataSize = (status->aid == 0) ? childSize : parentSize;
                    func_037d1464(cb);

                    if (e->next == 0xffff) {
                        queue->tail = prev;
                    }
                    *link = e->next;
                    e->next = 0xffff;
                    if (status->sendQueueFreeList.tail == 0xffff) {
                        status->sendQueueFreeList.head = idx;
                    } else {
                        entries[status->sendQueueFreeList.tail].next = idx;
                    }
                    status->sendQueueFreeList.tail = idx;
                    idx = prev;
                }
                prev = idx;
                if (idx != 0xffff) {
                    link = &entries[idx].next;
                } else {
                    link = &queue->head;
                }
                if (idx != 0xffff) {
                    idx = entries[idx].next;
                } else {
                    idx = queue->head;
                }
            }
        }
    }
    FUN_037ca0c8(&status->sendQueueMutex);
}
