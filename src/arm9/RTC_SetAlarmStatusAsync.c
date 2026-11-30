// decomp: module=unk_autoload_0 addr=0x02339a48 name=RTC_SetAlarmStatusAsync
// Starts switching one of the two alarms on or off. Status2 is read first;
// RtcCommonCallback then patches the enable bit and writes it back.

#include "include/rtc.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

RTCResult RTC_SetAlarmStatusAsync(RTCAlarmChan chan, const RTCAlarmStatus *status, RTCCallback callback, void *arg)
{
    u32 enabled;

    if (chan >= RTC_ALARM_CHAN_MAX) {
        return RTC_RESULT_ILLEGAL_PARAMETER;
    }
    if (*status > RTC_ALARM_STATUS_ON) {
        return RTC_RESULT_ILLEGAL_PARAMETER;
    }

    enabled = OS_DisableInterrupts();
    if (G_023c35a0.lock != RTC_LOCK_OFF) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    G_023c35a0.lock = RTC_LOCK_ON;
    OS_RestoreInterrupts(enabled);

    switch (chan) {
    case RTC_ALARM_CHAN_1:
        G_023c35a0.sequence = RTC_SEQ_SET_ALARM1_STATUS;
        break;
    case RTC_ALARM_CHAN_2:
        G_023c35a0.sequence = RTC_SEQ_SET_ALARM2_STATUS;
        break;
    }
    G_023c35a0.index = 0;
    G_023c35a0.buffer[0] = (void *)status;
    G_023c35a0.callback = callback;
    G_023c35a0.callbackArg = arg;

    if (RTCi_ReadRawStatus2Async()) {
        return RTC_RESULT_SUCCESS;
    }
    G_023c35a0.lock = RTC_LOCK_OFF;
    return RTC_RESULT_SEND_ERROR;
}
