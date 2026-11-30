// Asks the ARM7 to write the clock adjust register from the raw mirror.

#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

BOOL RTCi_WriteRawAdjustAsync(void)
{
    return RtcSendPxiCommand(RTC_PXI_COMMAND_WRITE_ADJUST);
}
