// decomp: module=unk_autoload_0 addr=0x0232ce20 name=WMi_StartMPEx
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

int WMi_StartMPEx(WMCallbackFunc callback, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf,
                            u16 sendBufSize, const WMMPTmpParam *tmpParam)
{
    int result;
    WMStartMPReq req;
    WMStatus *status = WMi_GetSystemWork()->status;

    result = WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    DC_InvalidateRange(&status->aid, 2);
    DC_InvalidateRange(&status->pwrMgtMode, 2);
    if (status->aid != 0 && status->pwrMgtMode != 1)
        return WM_ERRCODE_ILLEGAL_STATE;
    DC_InvalidateRange(&status->mp_flag, 4);
    if (status->mp_flag == 1)
        return WM_ERRCODE_ILLEGAL_STATE;
    if (recvBufSize & 0x3f)
        return WM_ERRCODE_INVALID_PARAM;
    if (sendBufSize & 0x1f)
        return WM_ERRCODE_INVALID_PARAM;
    DC_InvalidateRange(&status->mp_ignoreSizePrecheckMode, 2);
    if (status->mp_ignoreSizePrecheckMode == 0) {
        if (recvBufSize < WM_GetMPReceiveBufferSize())
            return WM_ERRCODE_INVALID_PARAM;
        if (sendBufSize < WM_GetMPSendBufferSize())
            return WM_ERRCODE_INVALID_PARAM;
    }

    WMi_SetCallbackTable(WM_APIID_START_MP, callback);
    MIi_CpuClear32(0, &req, sizeof(req));
    req.apiid = WM_APIID_START_MP;
    req.recvBuf = (u32 *)recvBuf;
    req.recvBufSize = recvBufSize / 2;
    req.sendBuf = (u32 *)sendBuf;
    req.sendBufSize = sendBufSize;
    MIi_CpuClear32(0, req.param, sizeof(req.param));
    MIi_CpuCopy32(tmpParam, &req.tmpParam, sizeof(req.tmpParam));
    result = WMi_SendCommandDirect(&req, sizeof(req));
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
