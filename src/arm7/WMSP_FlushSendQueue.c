// decomp: module=arm7 addr=0x022d5540 name=WMSP_FlushSendQueue
// flags: -O4,s -noThumb

// After an MP exchange: folds the bits each queued port send reached into its
// sent bitmap (unless the exchange timed out), drops children that left, and
// then either keeps the entry for another try (moved to the ready queue) or
// finishes it with a PORT_SEND callback and frees it. Returns whether anything
// was kept. Only runs in the MP parent and child states.
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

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
    u16 retryCount;             /* 0x12 */
    u32 data;                   /* 0x14 */
    u32 callback;               /* 0x18 */
    u32 arg;                    /* 0x1c */
} WMSPSendEntry;

typedef struct WMSPQueue {
    u16 head;
    u16 tail;
} WMSPQueue;

typedef struct WMSPStatus {
    u16 state;                  /* 0x000 */
    unsigned char pad002[0x30 - 0x2];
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
    unsigned char pad720[0x734 - 0x720];
    int sendQueueInUse;         /* 0x734 */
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

extern int FUN_037cb520(void);
extern void FUN_037cb534(int enabled);

#define WM_STATE_MP_PARENT 9
#define WM_STATE_MP_CHILD 10
#define WM_SEND_QUEUE_END 0xffff
#define WM_PRIORITY_LEVEL 4

int WMSP_FlushSendQueue(int timeout, u16 pollBitmap)
{
    WMSPSendEntry *entries;
    u16 childBitmap;
    BOOL isParent;
    int sent;
    int i;
    u32 index;
    WMSPQueue *queue;
    WMSPSendEntry *e;
    WMSPStatus *status;
    u16 firstKept;
    u16 lastKept;
    WMPortSendCallback *cb;
    int enabled;
    u16 parentSize;
    u16 childSize;

    status = G_023190dc.status;
    entries = status->entries;
    sent = 0;
    if (status->state == WM_STATE_MP_PARENT) {
        isParent = TRUE;
    } else if (status->state == WM_STATE_MP_CHILD) {
        isParent = FALSE;
    } else {
        return 0;
    }

    FUN_037ca044(&status->lock);
    if (!status->sendQueueInUse) {
        FUN_037ca0c8(&status->lock);
        return 0;
    }
    if (!isParent) {
        childBitmap = 1;
    } else {
        enabled = FUN_037cb520();
        childBitmap = status->mpReadyBitmap;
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
                e->sentBitmap |= e->sentBitmapTmp & ~pollBitmap;
                e->restBitmap &= ~e->sentBitmap;
            }
            e->restBitmap &= childBitmap;
            e->sentBitmapTmp = 0;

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

                if (e->next == WM_SEND_QUEUE_END) {
                    queue->tail = WM_SEND_QUEUE_END;
                }
                queue->head = e->next;
                e->next = WM_SEND_QUEUE_END;
                if (status->freeTail == WM_SEND_QUEUE_END) {
                    status->freeHead = index;
                } else {
                    entries[status->freeTail].next = index;
                }
                status->freeTail = index;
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
    FUN_037ca0c8(&status->lock);
    return sent;
}
