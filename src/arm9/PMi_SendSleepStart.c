// decomp: module=unk_autoload_0 addr=0x023391f4 name=PMi_SendSleepStart
// Puts the system to sleep: syncs with the ARM7, turns the LCDs off and
// hands it the wake-up trigger and key pattern.

#include "include/pm.h"

#pragma thumb on

BOOL FUN_023396c0(u32 sw, PMLEDStatus led, BOOL skip, BOOL isSync);

u32 PMi_SendSleepStart(u16 trigger, u16 keyIntrData)
{
    u32 data[2];

    data[0] = SPI_PXI_START_BIT | SPI_PXI_END_BIT | (PM_PXI_COMMAND_SYNC << 8);
    PMi_SendPxiDataArray(data, 1);

    while (FUN_023396c0(0, PM_LED_BLINK_HIGH, FALSE, TRUE) != TRUE) {
    }

    data[0] = SPI_PXI_START_BIT | (PM_PXI_COMMAND_SLEEP_START << 8) | (trigger & 0xff);
    data[1] = SPI_PXI_END_BIT | (1 << SPI_PXI_INDEX_SHIFT) | (keyIntrData & 0xffff);
    PMi_SendPxiDataArray(data, 2);
    return 0;
}
