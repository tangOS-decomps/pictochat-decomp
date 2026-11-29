// decomp: module=arm7 addr=0x022d2fb8 name=WMSP_SetMPData
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// API 0xf: queues one port send for MP. A child always sends to the parent
// (bitmap 1). The PORT_SEND callback goes back at once unless the send was
// queued (result 2), in which case it follows when the frame is sent.

extern WMPortSendCallback *func_037d14bc(void);
extern void func_037d1464(WMPortSendCallback *msg);

void WMSP_SetMPData(u32 *args)
{
    const u16 *sendData;
    u16 sendDataSize;
    u32 destBitmap;
    u16 port;
    u16 priority;
    WMCallbackFunc callback;
    void *arg;
    int result;
    u16 childBitmap;
    u16 aid;
    WMPortSendCallback *cb;
    u16 childSize;
    u16 parentSize;
    WMStatus *status;

    status = wmspW.status;
    sendData = (const u16 *)args[1];
    sendDataSize = (u16)args[2];
    destBitmap = args[3];
    port = (u16)args[4];
    priority = (u16)args[5];
    callback = (WMCallbackFunc)args[6];
    arg = (void *)args[7];
    childBitmap = status->child_bitmap;
    aid = status->aid;

    if (aid != 0) {
        destBitmap = 1;
    }
    if (status->mp_flag == 0) {
        result = 3;
    } else if ((destBitmap & childBitmap) == 0) {
        result = 0;
    } else {
        result = WMSP_PutSendQueue(childBitmap, priority, port, destBitmap, sendData,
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
    cb->restBitmap = (result == 0xa) ? (destBitmap & childBitmap) : 0;
    cb->sentBitmap = 0;
    cb->length = sendDataSize;
    cb->data = sendData;
    cb->callback = callback;
    cb->arg = arg;
    cb->seqNo = 0xffff;
    parentSize = status->mp_parentSize;
    childSize = status->mp_childSize;
    cb->maxSendDataSize = (status->aid == 0) ? parentSize : childSize;
    cb->maxRecvDataSize = (status->aid == 0) ? childSize : parentSize;
    func_037d1464(cb);
}
