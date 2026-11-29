// decomp: module=unk_autoload_0 addr=0x02339250 name=PM_SendUtilityCommandAsync
// Starts a utility command on the ARM7 (LED, backlight, power, amp...).
// The 16-bit answer lands in *retValue when the reply arrives.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

u32 PM_SendUtilityCommandAsync(u32 number, u32 parameter, u16 *retValue, PMCallback callback, void *arg)
{
    if (!PMi_Lock()) {
        return PM_RESULT_BUSY;
    }
    G_023c3564.callback = callback;
    G_023c3564.callbackArg = arg;
    G_023c3564.buffer = retValue;

    PMi_SendPxiData(SPI_PXI_START_BIT | (PM_PXI_COMMAND_UTILITY << 8) | (u8)number);
    PMi_SendPxiData(SPI_PXI_END_BIT | (1 << SPI_PXI_INDEX_SHIFT) | (u16)parameter);
    return PM_RESULT_SUCCESS;
}
