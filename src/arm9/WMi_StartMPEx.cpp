//cpp
// decomp: module=unk_autoload_0 addr=0x0232ce20 name=WMi_StartMPEx
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WMi_StartMPEx(WMCallbackFunc callback, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf,
                            u16 sendBufSize, const WMMPTmpParam *tmpParam)
{
    int result;
    WMStartMPReq req;
    WMStatus *status = FUN_0232c4d0()->status;

    result = FUN_0232c520(2, WM_STATE_PARENT, WM_STATE_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    _ZN4CP1519InvalidateDataCacheEjj(&status->aid, 2);
    _ZN4CP1519InvalidateDataCacheEjj(&status->unk_0c6, 2);
    if (status->aid != 0 && status->unk_0c6 != 1)
        return WM_ERRCODE_ILLEGAL_STATE;
    _ZN4CP1519InvalidateDataCacheEjj(&status->mp_flag, 4);
    if (status->mp_flag == 1)
        return WM_ERRCODE_ILLEGAL_STATE;
    if (recvBufSize & 0x3f)
        return WM_ERRCODE_INVALID_PARAM;
    if (sendBufSize & 0x1f)
        return WM_ERRCODE_INVALID_PARAM;
    _ZN4CP1519InvalidateDataCacheEjj(&status->mp_ignoreSizePrecheckMode, 2);
    if (status->mp_ignoreSizePrecheckMode == 0) {
        if (recvBufSize < WM_GetMPReceiveBufferSize())
            return WM_ERRCODE_INVALID_PARAM;
        if (sendBufSize < WM_GetMPSendBufferSize())
            return WM_ERRCODE_INVALID_PARAM;
    }

    FUN_0232c3bc(WM_APIID_START_MP, callback);
    FUN_02337440(0, &req, sizeof(req));
    req.apiid = WM_APIID_START_MP;
    req.recvBuf = (u32 *)recvBuf;
    req.recvBufSize = recvBufSize / 2;
    req.sendBuf = (u32 *)sendBuf;
    req.sendBufSize = sendBufSize;
    FUN_02337440(0, req.param, sizeof(req.param));
    FUN_02337454(tmpParam, &req.tmpParam, sizeof(req.tmpParam));
    result = FUN_0232c484(&req, sizeof(req));
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
