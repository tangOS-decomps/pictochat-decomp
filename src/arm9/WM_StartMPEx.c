// decomp: module=unk_autoload_0 addr=0x0232cf20 name=WM_StartMPEx
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/wm/wm.h"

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
