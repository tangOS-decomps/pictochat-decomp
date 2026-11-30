// decomp: module=unk_autoload_0 addr=0x0232cc64 name=WM_StartScan
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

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
