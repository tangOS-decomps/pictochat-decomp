// decomp: module=arm7 addr=0x022d2fb8 name=WMSP_SetMPData
// flags: -O4,s -noThumb

// API 0xf: queues one port send for MP. A child always sends to the parent
// (bitmap 1). The PORT_SEND callback goes back at once unless the send was
// queued (result 2), in which case it follows when the frame is sent.
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WMSPStatus {
    unsigned char pad000[0xc];
    int mpActive;               /* 0x00c */
    unsigned char pad010[0x30 - 0x10];
    u16 mpParentSize;           /* 0x030 */
    u16 mpChildSize;            /* 0x032 */
    unsigned char pad034[0x182 - 0x34];
    u16 mpReadyBitmap;          /* 0x182 */
    unsigned char pad184[0x188 - 0x184];
    u16 aid;                    /* 0x188 */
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
extern int WMSP_PutSendQueue(u16 childBitmap, u16 priority, u16 port, u32 destBitmap,
                        u32 sendData, u16 sendDataSize, u32 callback, u32 arg);

void WMSP_SetMPData(u32 *args)
{
    u32 sendData;
    u16 sendDataSize;
    u32 destBitmap;
    u16 port;
    u16 priority;
    u32 callback;
    u32 arg;
    int result;
    u16 readyBitmap;
    u16 aid;
    WMPortSendCallback *cb;
    u16 childSize;
    u16 parentSize;
    WMSPStatus *status;


    status = G_023190dc.status;
    sendData = args[1];
    sendDataSize = (u16)args[2];
    destBitmap = args[3];
    port = (u16)args[4];
    priority = (u16)args[5];
    callback = args[6];
    arg = args[7];
    readyBitmap = status->mpReadyBitmap;
    aid = status->aid;

    if (aid != 0) {
        destBitmap = 1;
    }
    if (status->mpActive == 0) {
        result = 3;
    } else if ((destBitmap & readyBitmap) == 0) {
        result = 0;
    } else {
        result = WMSP_PutSendQueue(readyBitmap, priority, port, destBitmap, sendData,
                              sendDataSize, callback, arg);
    }
    if (result == 2) {
        return;
    }
    cb = func_037d14bc();
    cb->apiid = 0x81;
    cb->errcode = result;
    cb->state = 0x14;
    cb->port = port;
    cb->destBitmap = destBitmap;
    cb->restBitmap = (result == 0xa) ? (destBitmap & readyBitmap) : 0;
    cb->sentBitmap = 0;
    cb->size = sendDataSize;
    cb->data = sendData;
    cb->callback = callback;
    cb->arg = arg;
    cb->seqNo = 0xffff;
    parentSize = status->mpParentSize;
    childSize = status->mpChildSize;
    cb->maxSendDataSize = (status->aid == 0) ? parentSize : childSize;
    cb->maxRecvDataSize = (status->aid == 0) ? childSize : parentSize;
    func_037d1464(cb);
}
