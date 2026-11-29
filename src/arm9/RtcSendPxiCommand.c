// decomp: module=unk_autoload_0 addr=0x02339e9c name=RtcSendPxiCommand
// Sends one RTC command word to the ARM7. FALSE if the FIFO was full.

#include "include/rtc.h"
#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"

#pragma thumb on

BOOL RtcSendPxiCommand(u32 command)
{
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_RTC, (command << RTC_PXI_COMMAND_SHIFT) & RTC_PXI_COMMAND_MASK, FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}
