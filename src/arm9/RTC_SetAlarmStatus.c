// decomp: module=unk_autoload_0 addr=0x02339ac0 name=RTC_SetAlarmStatus
// Synchronous RTC_SetAlarmStatusAsync.

#include "include/rtc.h"

#pragma thumb on

RTCResult FUN_02339a48(RTCAlarmChan chan, const RTCAlarmStatus *status, RTCCallback callback, void *arg);

RTCResult RTC_SetAlarmStatus(RTCAlarmChan chan, const RTCAlarmStatus *status)
{
    G_023c35a0.commonResult = FUN_02339a48(chan, status, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
