// decomp: module=unk_autoload_0 addr=0x02339e78 name=RTCi_ReadRawStatus2Async
// Asks the ARM7 to read status register 2.

#include "include/rtc.h"

#pragma thumb on

BOOL FUN_02339e9c(u32 command);

BOOL RTCi_ReadRawStatus2Async(void)
{
    return FUN_02339e9c(RTC_PXI_COMMAND_READ_STATUS2);
}
