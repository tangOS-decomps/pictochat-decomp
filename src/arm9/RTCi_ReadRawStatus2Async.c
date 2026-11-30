// decomp: module=unk_autoload_0 addr=0x02339e78 name=RTCi_ReadRawStatus2Async
// Asks the ARM7 to read status register 2.

#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"

#pragma thumb on

BOOL RTCi_ReadRawStatus2Async(void)
{
    return RtcSendPxiCommand(RTC_PXI_COMMAND_READ_STATUS2);
}
