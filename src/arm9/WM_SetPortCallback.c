// decomp: module=unk_autoload_0 addr=0x0232c8c0 name=WM_SetPortCallback
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/wm/wm.h"

int WM_SetPortCallback(u16 port, WMCallbackFunc callback, void *arg)
{
    WMArm9Buf *p;
    int result;
    u32 e;
    WMPortRecvCallback cb_Port;

    if (callback != NULL) {
        MI_CpuFill8(&cb_Port, 0, sizeof(WMPortRecvCallback));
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
        OS_GetMacAddress(cb_Port.macAddress);
    }
    e = OS_DisableInterrupts();
    result = WMi_CheckInitialized();
    if (result != WM_ERRCODE_SUCCESS) {
        OS_RestoreInterrupts(e);
        return result;
    }
    p = WMi_GetSystemWork();
    p->portCallbackTable[port] = callback;
    p->portCallbackArgument[port] = arg;
    if (callback != NULL) {
        cb_Port.connectedAidBitmap = WM_GetConnectedAIDs();
        cb_Port.myAid = WM_GetAID();
        callback(&cb_Port);
    }
    OS_RestoreInterrupts(e);
    return WM_ERRCODE_SUCCESS;
}
