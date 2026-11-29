// decomp: module=unk_autoload_0 addr=0x02339e6c name=RTCi_ReadRawDateTimeAsync
// Asks the ARM7 to read the date and time registers.

#include "include/rtc.h"

#pragma thumb on

BOOL FUN_02339e9c(u32 command);

BOOL RTCi_ReadRawDateTimeAsync(void)
{
    return FUN_02339e9c(RTC_PXI_COMMAND_READ_DATETIME);
}
