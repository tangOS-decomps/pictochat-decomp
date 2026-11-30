// decomp: module=unk_autoload_0 addr=0x02339948 name=RTC_GetDateTimeAsync
// Starts reading the date and time; the converted values land in *date and
// *time when the ARM7 answers.

#include "include/rtc.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

RTCResult RTC_GetDateTimeAsync(RTCDate *date, RTCTime *time, RTCCallback callback, void *arg)
{
    u32 enabled;

    enabled = OS_DisableInterrupts();
    if (G_023c35a0.lock != RTC_LOCK_OFF) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    G_023c35a0.lock = RTC_LOCK_ON;
    OS_RestoreInterrupts(enabled);

    G_023c35a0.sequence = RTC_SEQ_GET_DATETIME;
    G_023c35a0.index = 0;
    G_023c35a0.buffer[0] = date;
    G_023c35a0.buffer[1] = time;
    G_023c35a0.callback = callback;
    G_023c35a0.callbackArg = arg;

    if (RTCi_ReadRawDateTimeAsync()) {
        return RTC_RESULT_SUCCESS;
    }
    G_023c35a0.lock = RTC_LOCK_OFF;
    return RTC_RESULT_SEND_ERROR;
}
