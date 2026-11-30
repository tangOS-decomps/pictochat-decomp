// decomp: module=unk_autoload_0 addr=0x0232cd10 name=WM_StartConnectEx
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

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
