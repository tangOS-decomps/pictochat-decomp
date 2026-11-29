// decomp: module=arm7 addr=0x022d5870 name=WMSP_CleanSendQueue
// flags: -O4,s -noThumb
#include "include/nitro/wm/wm_sp.h"

// Drops the AIDs in aidBitmap from every queued MP port send. An entry left
// with no destinations is finished: its PORT_SEND callback goes out and the
// entry returns to the free list. The ROM walks the ready queues twice.
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WMSPSendEntry {
    u16 next;                   /* 0x00 */
    u16 port;                   /* 0x02 */
    u16 destBitmap;             /* 0x04 */
    u16 restBitmap;             /* 0x06 */
    u16 sentBitmap;             /* 0x08 */
    u16 sentBitmapTmp;          /* 0x0a */
    u16 unk_0c;                 /* 0x0c */
    u16 size;                   /* 0x0e */
    u16 seqNo;                  /* 0x10 */
    u16 unk_12;                 /* 0x12 */
    u32 data;                   /* 0x14 */
    u32 callback;               /* 0x18 */
    u32 arg;                    /* 0x1c */
} WMSPSendEntry;

typedef struct WMSPQueue {
    u16 head;
    u16 tail;
} WMSPQueue;

typedef struct WMSPStatus {
    unsigned char pad000[0x30];
    u16 mpParentSize;           /* 0x030 */
    u16 mpChildSize;            /* 0x032 */
    unsigned char pad034[0x182 - 0x34];
    u16 mpReadyBitmap;          /* 0x182 */
    unsigned char pad184[0x188 - 0x184];
    u16 aid;                    /* 0x188 */
    unsigned char pad18a[0x2f8 - 0x18a];
    WMSPSendEntry entries[0x20]; /* 0x2f8 */
    u16 freeHead;               /* 0x6f8 */
    u16 freeTail;               /* 0x6fa */
    WMSPQueue sendQueue[4];     /* 0x6fc */
    WMSPQueue readyQueue[4];    /* 0x70c */
    int lock;                   /* 0x71c */
} WMSPStatus;

typedef struct WMSPWork {
    unsigned char pad000[0x550];
    WMSPStatus *status;         /* 0x550 */
} WMSPWork;

typedef struct WMPortSendCallback {
    u16 apiid;                  /* 0x00 */
    u16 errcode;                /* 0x02 */
    u16 wlCmdID;                /* 0x04 */
    u16 wlResult;               /* 0x06 */
    u16 state;                  /* 0x08 */
    u16 port;                   /* 0x0a */
    u16 destBitmap;             /* 0x0c */
    u16 restBitmap;             /* 0x0e */
    u16 sentBitmap;             /* 0x10 */
    u16 rsv;                    /* 0x12 */
    u32 data;                   /* 0x14 */
    u16 size;                   /* 0x18 */
    u16 seqNo;                  /* 0x1a */
    u32 callback;               /* 0x1c */
    u32 arg;                    /* 0x20 */
    u16 maxSendDataSize;        /* 0x24 */
    u16 maxRecvDataSize;        /* 0x26 */
} WMPortSendCallback;

extern WMSPWork G_023190dc;

extern WMPortSendCallback *func_037d14bc(void);
extern void func_037d1464(WMPortSendCallback *msg);
extern void FUN_037ca044(void *lock);
extern void FUN_037ca0c8(void *lock);

void WMSP_CleanSendQueue(u16 aidBitmap)
{
    u32 mask;
    WMSPSendEntry *entries;
    int i;
    WMSPQueue *queue;
    WMSPSendEntry *e;
    WMSPStatus *status;
    u16 idx;
    int j;
    WMSPQueue *queues;
    u16 *link;
    u16 prev;
    WMPortSendCallback *cb;
    u16 childSize;
    u16 parentSize;

    status = G_023190dc.status;
    entries = status->entries;
    mask = ~aidBitmap & status->mpReadyBitmap;
    FUN_037ca044(&status->lock);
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
                e->sentBitmapTmp &= mask;
                if (e->restBitmap == 0) {
                    cb = func_037d14bc();
                    cb->apiid = 0x81;
                    cb->errcode = 0;
                    cb->state = 0x14;
                    cb->port = e->port;
                    cb->destBitmap = e->destBitmap;
                    cb->restBitmap = e->restBitmap;
                    cb->sentBitmap = e->sentBitmap;
                    cb->size = e->size;
                    cb->data = e->data;
                    cb->callback = e->callback;
                    cb->arg = e->arg;
                    cb->seqNo = e->seqNo;
                    parentSize = status->mpParentSize;
                    childSize = status->mpChildSize;
                    cb->maxSendDataSize = (status->aid == 0) ? parentSize : childSize;
                    cb->maxRecvDataSize = (status->aid == 0) ? childSize : parentSize;
                    func_037d1464(cb);

                    if (e->next == 0xffff) {
                        queue->tail = prev;
                    }
                    *link = e->next;
                    e->next = 0xffff;
                    if (status->freeTail == 0xffff) {
                        status->freeHead = idx;
                    } else {
                        entries[status->freeTail].next = idx;
                    }
                    status->freeTail = idx;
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
    FUN_037ca0c8(&status->lock);
}
