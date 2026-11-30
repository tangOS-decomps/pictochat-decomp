// flags: -O4,p
#include "include/rtc.h"
#include "include/nitro/rtc/rtc.h"
#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"

#pragma push
// Asks the ARM7 to read the date and time registers.

#pragma thumb on

BOOL RTCi_ReadRawDateTimeAsync(void)
{
    return RtcSendPxiCommand(RTC_PXI_COMMAND_READ_DATETIME);
}
#pragma pop

#pragma push
// Asks the ARM7 to read status register 2.

#pragma thumb on

BOOL RTCi_ReadRawStatus2Async(void)
{
    return RtcSendPxiCommand(RTC_PXI_COMMAND_READ_STATUS2);
}
#pragma pop

#pragma push
// Asks the ARM7 to write status register 2 from the raw mirror.

#pragma thumb on

BOOL RTCi_WriteRawStatus2Async(void)
{
    return RtcSendPxiCommand(RTC_PXI_COMMAND_WRITE_STATUS2);
}
#pragma pop

#pragma push
// Asks the ARM7 to write the clock adjust register from the raw mirror.

#pragma thumb on

BOOL RTCi_WriteRawAdjustAsync(void)
{
    return RtcSendPxiCommand(RTC_PXI_COMMAND_WRITE_ADJUST);
}
#pragma pop

#pragma push
// Sends one RTC command word to the ARM7. FALSE if the FIFO was full.

#pragma thumb on

BOOL RtcSendPxiCommand(u32 command)
{
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_RTC, (command << RTC_PXI_COMMAND_SHIFT) & RTC_PXI_COMMAND_MASK, FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}
#pragma pop
