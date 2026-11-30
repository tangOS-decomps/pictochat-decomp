// flags: -O4,p
#include "include/wm_work.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/wm/wm.h"
#include "include/nitro/os/cache.h"

#pragma push
#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on

int WM_GetMPSendBufferSize(void)
{
    WMArm9Buf *p = WMi_GetSystemWork();

    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD) != WM_ERRCODE_SUCCESS)
        return 0;
    DC_InvalidateRange(&p->status->mp_flag, 4);
    if (p->status->mp_flag == 1)
        return 0;
    DC_InvalidateRange(&p->status->mp_maxSendSize, 4);
    return (p->status->mp_maxSendSize + 0x1f) & ~0x1f;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_GetMPReceiveBufferSize(void)
{
    int mtu;
    int isParent;
    WMArm9Buf *p = WMi_GetSystemWork();

    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD) != WM_ERRCODE_SUCCESS)
        return 0;
    DC_InvalidateRange(&p->status->mp_flag, 4);
    if (p->status->mp_flag == 1)
        return 0;
    DC_InvalidateRange(&p->status->aid, 2);
    isParent = (p->status->aid == 0) ? 1 : 0;
    DC_InvalidateRange(&p->status->mp_maxRecvSize, 2);
    mtu = p->status->mp_maxRecvSize;
    if (isParent == 1) {
        DC_InvalidateRange(&p->status->pparam.maxEntry, 2);
        return (((mtu + 0xc) * p->status->pparam.maxEntry + 0x29) & ~0x1f) * 2;
    }
    return ((mtu + 0x51) & ~0x1f) * 2;
}
#pragma pop

#pragma push
#pragma thumb on

// Bitmap of the channels this console may use, as left in shared memory by
// the system. 0x8000 means WM has not been initialised yet.
#define HW_WM_CHANNEL_BUF 0x02fffcfa
#define WM_GET_ALLOWED_CHANNEL_BEFORE_INIT 0x8000

u16 WM_GetAllowedChannel(void)
{
    if (WMi_CheckInitialized() != WM_ERRCODE_SUCCESS)
        return WM_GET_ALLOWED_CHANNEL_BEFORE_INIT;
    return *(u16 *)HW_WM_CHANNEL_BUF;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_GetLinkLevel(void)
{
    WMArm9Buf *p = WMi_GetSystemWork();

    if (WMi_CheckInitialized() != WM_ERRCODE_SUCCESS)
        return 0;
    DC_InvalidateRange(&p->status->state, 2);
    switch (p->status->state) {
    case WM_STATE_MP_PARENT:
        DC_InvalidateRange(&p->status->child_bitmap, 2);
        if (p->status->child_bitmap == 0)
            return 0;
    case WM_STATE_MP_CHILD:
    case WM_STATE_DCF_CHILD:
        DC_InvalidateRange(&p->status->linkLevel, 2);
        return p->status->linkLevel;
    }
    return 0;
}
#pragma pop
