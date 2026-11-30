// decomp: module=unk_autoload_0 addr=0x0233999c name=RTC_GetDateTime
// Synchronous RTC_GetDateTimeAsync.

#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

RTCResult RTC_GetDateTime(RTCDate *date, RTCTime *time)
{
    G_023c35a0.commonResult = RTC_GetDateTimeAsync(date, time, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
