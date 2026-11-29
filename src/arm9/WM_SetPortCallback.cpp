//cpp
// decomp: module=unk_autoload_0 addr=0x0232c8c0 name=WM_SetPortCallback
#pragma thumb on
#include "include/wm_work.h"

extern "C" {

void FUN_023374f0(void *dst, int value, u32 size);
void FUN_02332188(u8 *macAddress);

int WM_SetPortCallback(u16 port, WMCallbackFunc callback, void *arg)
{
    WMArm9Buf *p;
    int result;
    u32 e;
    WMPortRecvCallback cb_Port;

    if (callback != NULL) {
        FUN_023374f0(&cb_Port, 0, sizeof(WMPortRecvCallback));
        cb_Port.apiid = WM_APIID_PORT_RECV;
        cb_Port.errcode = WM_ERRCODE_SUCCESS;
        cb_Port.state = WM_STATECODE_PORT_INIT;
        cb_Port.port = port;
        cb_Port.recvBuf = NULL;
        cb_Port.data = NULL;
        cb_Port.length = 0;
        cb_Port.seqNo = 0xffff;
        cb_Port.arg = arg;
        cb_Port.aid = 0;
        FUN_02332188(cb_Port.macAddress);
    }
    e = OS_DisableInterrupts();
    result = FUN_0232c4dc();
    if (result != WM_ERRCODE_SUCCESS) {
        OS_RestoreInterrupts(e);
        return result;
    }
    p = FUN_0232c4d0();
    p->portCallbackTable[port] = callback;
    p->portCallbackArgument[port] = arg;
    if (callback != NULL) {
        cb_Port.connectedAidBitmap = FUN_0232c85c();
        cb_Port.myAid = FUN_0232c838();
        callback(&cb_Port);
    }
    OS_RestoreInterrupts(e);
    return WM_ERRCODE_SUCCESS;
}
}
