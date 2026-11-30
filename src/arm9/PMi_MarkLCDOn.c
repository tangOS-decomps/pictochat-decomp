// decomp: module=unk_autoload_0 addr=0x023398f4 name=PMi_MarkLCDOn
// Records the VBlank count at which the LCDs came on; PMi_SetLCDPower uses
// it to keep them on for a couple of frames before switching off again.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_MarkLCDOn(void)
{
    G_023c3564.lcdOnCount = HW_VBLANK_COUNT;
}
