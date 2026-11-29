// decomp: module=arm7 addr=0x022d5540 name=WMSP_FlushSendQueue
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// After an MP exchange: folds the bits each queued port send reached into its
// sent bitmap (unless the exchange timed out), drops children that left, and
// then either keeps the entry for another try (moved to the ready queue) or
// finishes it with a PORT_SEND callback and frees it. Returns whether anything
// was kept. Only runs in the MP parent and child states.

extern WMPortSendCallback *func_037d14bc(void);
extern void func_037d1464(WMPortSendCallback *msg);
extern void FUN_037ca044(OSMutex *mutex);
extern void FUN_037ca0c8(OSMutex *mutex);

extern int FUN_037cb520(void);
extern void FUN_037cb534(int enabled);

int WMSP_FlushSendQueue(int timeout, u16 pollBitmap)
{
    WMPortSendQueueData *entries;
    u16 childBitmap;
    BOOL isParent;
    int sent;
    int i;
    u32 index;
    WMPortSendQueue *queue;
    WMPortSendQueueData *e;
    WMStatus *status;
    u16 firstKept;
    u16 lastKept;
    WMPortSendCallback *cb;
    int enabled;
    u16 parentSize;
    u16 childSize;

    status = wmspW.status;
    entries = status->sendQueueData;
    sent = 0;
    if (status->state == WM_STATE_MP_PARENT) {
        isParent = TRUE;
    } else if (status->state == WM_STATE_MP_CHILD) {
        isParent = FALSE;
    } else {
        return 0;
    }

    FUN_037ca044(&status->sendQueueMutex);
    if (!status->sendQueueInUse) {
        FUN_037ca0c8(&status->sendQueueMutex);
        return 0;
    }
    if (!isParent) {
        childBitmap = 1;
    } else {
        enabled = FUN_037cb520();
        childBitmap = status->child_bitmap;
        FUN_037cb534(enabled);
    }

    for (i = 0; i < WM_PRIORITY_LEVEL; i++) {
        queue = &status->sendQueue[i];
        index = queue->head;
        lastKept = WM_SEND_QUEUE_END;
        firstKept = WM_SEND_QUEUE_END;

        while (index != WM_SEND_QUEUE_END) {
            e = &entries[index];
            if (timeout == 0) {
                e->sentBitmap |= e->sendingBitmap & ~pollBitmap;
                e->restBitmap &= ~e->sentBitmap;
            }
            e->restBitmap &= childBitmap;
            e->sendingBitmap = 0;

            if (e->restBitmap != 0 && ((e->port & 8) || e->retryCount != 0)) {
                sent = 1;
                if (e->retryCount != 0) {
                    e->retryCount--;
                }
                if (e->next == WM_SEND_QUEUE_END) {
                    queue->tail = WM_SEND_QUEUE_END;
                }
                queue->head = e->next;
                e->next = WM_SEND_QUEUE_END;
                if (lastKept == WM_SEND_QUEUE_END) {
                    firstKept = index;
                } else {
                    entries[lastKept].next = index;
                }
                lastKept = index;
            } else {
                cb = func_037d14bc();
                cb->apiid = 0x81;
                cb->errcode = (e->restBitmap == 0) ? 0 : 0xf;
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

                if (e->next == WM_SEND_QUEUE_END) {
                    queue->tail = WM_SEND_QUEUE_END;
                }
                queue->head = e->next;
                e->next = WM_SEND_QUEUE_END;
                if (status->sendQueueFreeList.tail == WM_SEND_QUEUE_END) {
                    status->sendQueueFreeList.head = index;
                } else {
                    entries[status->sendQueueFreeList.tail].next = index;
                }
                status->sendQueueFreeList.tail = index;
            }
            index = queue->head;
        }

        if (lastKept != WM_SEND_QUEUE_END) {
            entries[lastKept].next = status->readyQueue[i].head;
            if (status->readyQueue[i].tail == WM_SEND_QUEUE_END) {
                status->readyQueue[i].tail = lastKept;
            }
            status->readyQueue[i].head = firstKept;
        }
    }

    status->sendQueueInUse = 0;
    FUN_037ca0c8(&status->sendQueueMutex);
    return sent;
}
