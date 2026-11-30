// decomp: module=unk_autoload_0 addr=0x02339a24 name=RTCi_SetRegAdjust
// Synchronous RTCi_SetRegAdjustAsync.

#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

RTCResult RTCi_SetRegAdjust(const RTCRawAdjust *adjust)
{
    G_023c35a0.commonResult = RTCi_SetRegAdjustAsync(adjust, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
