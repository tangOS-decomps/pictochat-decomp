// decomp: module=unk_autoload_0 addr=0x02339ac0 name=RTC_SetAlarmStatus
// Synchronous RTC_SetAlarmStatusAsync.

#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

RTCResult RTC_SetAlarmStatus(RTCAlarmChan chan, const RTCAlarmStatus *status)
{
    G_023c35a0.commonResult = RTC_SetAlarmStatusAsync(chan, status, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
