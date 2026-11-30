// decomp: module=unk_autoload_0 addr=0x023399c0 name=RTCi_SetRegAdjustAsync
// Starts writing the clock adjust register.

#include "include/rtc.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

RTCResult RTCi_SetRegAdjustAsync(const RTCRawAdjust *adjust, RTCCallback callback, void *arg)
{
    u32 enabled;

    ((RTCRawAdjust *)&HW_RTC_RAW_DATA[1])->adjust = adjust->adjust;

    enabled = OS_DisableInterrupts();
    if (G_023c35a0.lock != RTC_LOCK_OFF) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    G_023c35a0.lock = RTC_LOCK_ON;
    OS_RestoreInterrupts(enabled);

    G_023c35a0.sequence = RTC_SEQ_SET_REG_ADJUST;
    G_023c35a0.index = 0;
    G_023c35a0.callback = callback;
    G_023c35a0.callbackArg = arg;

    if (RTCi_WriteRawAdjustAsync()) {
        return RTC_RESULT_SUCCESS;
    }
    G_023c35a0.lock = RTC_LOCK_OFF;
    return RTC_RESULT_SEND_ERROR;
}
