// flags: -O4,p
#include "include/wm_work.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

#pragma push
#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on

int WM_StartMPEx(WMCallbackFunc callback, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf,
                            u16 sendBufSize, u16 mpFreq, u16 defaultRetryCount,
                            int minPollBmpMode, int singlePacketMode, int fixFreqMode,
                            int ignoreFatalError)
{
    WMMPTmpParam tmpParam;

    MIi_CpuClear32(0, &tmpParam, sizeof(tmpParam));
    tmpParam.mask = WM_MP_PARAM_MIN_FREQUENCY | WM_MP_PARAM_FREQUENCY |
                    WM_MP_PARAM_DEFAULT_RETRY_COUNT | WM_MP_PARAM_MIN_POLL_BMP_MODE |
                    WM_MP_PARAM_SINGLE_PACKET_MODE | WM_MP_PARAM_IGNORE_FATAL_ERROR_MODE;
    tmpParam.minFrequency = mpFreq;
    tmpParam.frequency = mpFreq;
    tmpParam.defaultRetryCount = defaultRetryCount;
    tmpParam.minPollBmpMode = (u8)minPollBmpMode;
    tmpParam.singlePacketMode = (u8)singlePacketMode;
    tmpParam.ignoreFatalErrorMode = (u8)ignoreFatalError;
    if (fixFreqMode && mpFreq) {
        tmpParam.mask |= WM_MP_PARAM_MAX_FREQUENCY;
        tmpParam.maxFrequency = mpFreq;
    }
    return WMi_StartMPEx(callback, recvBuf, recvBufSize, sendBuf, sendBufSize, &tmpParam);
}
#pragma pop

#pragma push
#pragma thumb on

int WM_SetMPDataToPortEx(WMCallbackFunc callback, void *arg, const u16 *sendData, u16 sendDataSize,
                            u16 destBitmap, u16 port, u16 prio)
{
    int result;
    u16 childBitmap = 1;
    WMStatus *status = WMi_GetSystemWork()->status;

    result = WMi_CheckStateEx(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    DC_InvalidateRange(&status->aid, 2);
    if (status->aid == 0) {
        DC_InvalidateRange(&status->child_bitmap, 2);
        childBitmap = status->child_bitmap;
        DC_InvalidateRange(&status->mp_readyBitmap, 2);
    }
    if (sendData == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (childBitmap == 0)
        return WM_ERRCODE_NO_CHILD;
    DC_InvalidateRange(&status->mp_sendBuf, 2);
    if (sendData == status->mp_sendBuf)
        return WM_ERRCODE_INVALID_PARAM;
    if (sendDataSize > 512)
        return WM_ERRCODE_INVALID_PARAM;
    if (sendDataSize == 0)
        return WM_ERRCODE_INVALID_PARAM;

    DC_StoreRange((void *)sendData, sendDataSize);
    result = WMi_SendCommand(WM_APIID_SET_MP_DATA, 7, sendData, sendDataSize, destBitmap, port, prio,
                          callback, arg);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_EndMP(WMCallbackFunc callback)
{
    int result;
    WMArm9Buf *p = WMi_GetSystemWork();

    result = WMi_CheckStateEx(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    DC_InvalidateRange(&p->status->mp_flag, 4);
    if (p->status->mp_flag == 0)
        return WM_ERRCODE_ILLEGAL_STATE;
    WMi_SetCallbackTable(WM_APIID_END_MP, callback);
    result = WMi_SendCommand(WM_APIID_END_MP, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
#pragma pop
