// decomp: module=unk_autoload_0 addr=0x02339a24 name=RTCi_SetRegAdjust
// Synchronous RTCi_SetRegAdjustAsync.

#include "include/rtc.h"

#pragma thumb on

RTCResult FUN_023399c0(const RTCRawAdjust *adjust, RTCCallback callback, void *arg);

RTCResult RTCi_SetRegAdjust(const RTCRawAdjust *adjust)
{
    G_023c35a0.commonResult = FUN_023399c0(adjust, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
