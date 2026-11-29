// decomp: module=unk_autoload_0 addr=0x02339e84 name=RTCi_WriteRawStatus2Async
// Asks the ARM7 to write status register 2 from the raw mirror.

#include "include/rtc.h"

#pragma thumb on

BOOL FUN_02339e9c(u32 command);

BOOL RTCi_WriteRawStatus2Async(void)
{
    return FUN_02339e9c(RTC_PXI_COMMAND_WRITE_STATUS2);
}
