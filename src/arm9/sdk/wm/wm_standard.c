// flags: -O4,p
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/mi/memory.h"

#pragma push
#pragma thumb on

int WM_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo)
{
    return WMi_Initialize(wmSysBuf, callback, dmaNo, 0);
}
#pragma pop

#pragma push
#pragma thumb on

int WMi_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo, u32 miscFlags)
{
    int result;
    WMArm9Buf *p;

    result = WM_Init(wmSysBuf, dmaNo);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_INITIALIZE, callback);
    WMi_RegisterExitCallback();
    p = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_APIID_INITIALIZE, 4, p->WM7, p->status, p->fifo7to9, miscFlags);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_Reset(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckIdle();
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_RESET, callback);
    result = WMi_SendCommand(WM_APIID_RESET, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_End(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_END, callback);
    result = WMi_SendCommand(WM_APIID_END, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_SetParentParameter(WMCallbackFunc callback, const WMParentParam *pparam)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    if (pparam == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (pparam->userGameInfoLength != 0 && pparam->userGameInfo == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (pparam->parentMaxSize + (pparam->KS_Flag ? 42 : 0) > 512 ||
        pparam->childMaxSize + (pparam->KS_Flag ? 6 : 0) > 512)
        return WM_ERRCODE_INVALID_PARAM;

    WmCheckParentParameter(pparam);
    WMi_SetCallbackTable(WM_APIID_SET_P_PARAM, callback);
    DC_StoreRange((void *)pparam, sizeof(WMParentParam));
    if (pparam->userGameInfoLength != 0)
        DC_StoreRange(pparam->userGameInfo, pparam->userGameInfoLength);
    result = WMi_SendCommand(WM_APIID_SET_P_PARAM, 1, pparam);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

// Range check of a parent parameter block. WM_SetParentParameter calls it but
// does not act on the result (it only warned in debug builds).
int WmCheckParentParameter(const WMParentParam *param)
{
    if (param->userGameInfoLength > 0x70)
        return 0;
    if (param->beaconPeriod < 10 || param->beaconPeriod > 1000)
        return 0;
    if (param->channel < 1 || param->channel > 14)
        return 0;
    return 1;
}
#pragma pop

#pragma push
#pragma thumb on

int WMi_StartParentEx(WMCallbackFunc callback, u32 powerSave)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    {
        WMArm9Buf *p = WMi_GetSystemWork();
        p->myAid = 0;
        p->connectedAidBitmap = 0;
    }
    WMi_SetCallbackTable(WM_APIID_START_PARENT, callback);
    result = WMi_SendCommand(WM_APIID_START_PARENT, 1, powerSave);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_StartParent(WMCallbackFunc callback)
{
    return WMi_StartParentEx(callback, 1);
}
#pragma pop

#pragma push
#pragma thumb on

int WM_EndParent(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_PARENT);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_END_PARENT, callback);
    result = WMi_SendCommand(WM_APIID_END_PARENT, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_StartScan(WMCallbackFunc callback, const WMScanParam *param)
{
    int result;
    WMStartScanReq req;

    result = WMi_CheckStateEx(3, WM_STATE_IDLE, WM_STATE_CLASS1, WM_STATE_SCAN);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    if (param == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (param->scanBuf == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (param->channel < 1 || param->channel > 14)
        return WM_ERRCODE_INVALID_PARAM;

    WMi_SetCallbackTable(WM_APIID_START_SCAN, callback);
    req.apiid = WM_APIID_START_SCAN;
    req.channel = param->channel;
    req.scanBuf = param->scanBuf;
    req.maxChannelTime = param->maxChannelTime;
    req.bssid[0] = param->bssid[0];
    req.bssid[1] = param->bssid[1];
    req.bssid[2] = param->bssid[2];
    req.bssid[3] = param->bssid[3];
    req.bssid[4] = param->bssid[4];
    req.bssid[5] = param->bssid[5];
    result = WMi_SendCommandDirect(&req, sizeof(req));
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_EndScan(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_SCAN);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_END_SCAN, callback);
    result = WMi_SendCommand(WM_APIID_END_SCAN, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_StartConnectEx(WMCallbackFunc callback, const WMBssDesc *pInfo, const u8 *ssid,
                            u32 powerSave, u16 authMode)
{
    int result;
    WMStartConnectReq req;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    if (pInfo == NULL)
        return WM_ERRCODE_INVALID_PARAM;

    DC_StoreRange((void *)pInfo, pInfo->length * 2);
    {
        WMArm9Buf *p = WMi_GetSystemWork();
        p->myAid = 0;
        p->connectedAidBitmap = 0;
    }
    WMi_SetCallbackTable(WM_APIID_START_CONNECT, callback);
    req.apiid = WM_APIID_START_CONNECT;
    req.pInfo = pInfo;
    if (ssid != NULL)
        MI_CpuCopy8(ssid, req.ssid, sizeof(req.ssid));
    else
        MI_CpuFill8(req.ssid, 0, sizeof(req.ssid));
    req.powerSave = powerSave;
    req.authMode = authMode;
    result = WMi_SendCommandDirect(&req, sizeof(req));
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_Disconnect(WMCallbackFunc callback, u16 aid)
{
    int result;
    WMArm9Buf *p = WMi_GetSystemWork();

    result = WMi_CheckStateEx(5, WM_STATE_PARENT, WM_STATE_MP_PARENT, WM_STATE_CHILD,
                          WM_STATE_MP_CHILD, WM_STATE_DCF_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    if (p->status->state == WM_STATE_PARENT || p->status->state == WM_STATE_MP_PARENT) {
        if (aid < 1 || aid > 15)
            return WM_ERRCODE_INVALID_PARAM;
        DC_InvalidateRange(&p->status->child_bitmap, 2);
        if (!(p->status->child_bitmap & (1 << aid)))
            return WM_ERRCODE_NO_CHILD;
    } else {
        if (aid != 0)
            return WM_ERRCODE_INVALID_PARAM;
    }
    WMi_SetCallbackTable(WM_APIID_DISCONNECT, callback);
    result = WMi_SendCommand(WM_APIID_DISCONNECT, 1, 1 << aid);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop
