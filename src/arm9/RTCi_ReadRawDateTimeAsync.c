// decomp: module=unk_autoload_0 addr=0x02339e6c name=RTCi_ReadRawDateTimeAsync
// Asks the ARM7 to read the date and time registers.

#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

BOOL RTCi_ReadRawDateTimeAsync(void)
{
    return RtcSendPxiCommand(RTC_PXI_COMMAND_READ_DATETIME);
}
