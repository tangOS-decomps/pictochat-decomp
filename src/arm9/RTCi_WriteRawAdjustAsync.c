// decomp: module=unk_autoload_0 addr=0x02339e90 name=RTCi_WriteRawAdjustAsync
// Asks the ARM7 to write the clock adjust register from the raw mirror.

#include "include/rtc.h"

#pragma thumb on

BOOL FUN_02339e9c(u32 command);

BOOL RTCi_WriteRawAdjustAsync(void)
{
    return FUN_02339e9c(RTC_PXI_COMMAND_WRITE_ADJUST);
}
