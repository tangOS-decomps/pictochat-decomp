// decomp: module=unk_autoload_0 addr=0x02336334 name=GX_DispOff
// Turns the display off: parks the two-bit display mode from DISPCNT so
// GX_DispOn can restore it, clears it there, and tail-calls PMi_MarkLCDOn.

#pragma thumb on
#include "include/gx_state.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/gx/gx.h"

void GX_DispOff(void)
{
    u32 cnt = REG32(REG_DISPCNT);

    G_0236a178.isDispOn = FALSE;
    G_023c1910.dispMode = (u16)((cnt & DISPCNT_MODE_MASK) >> DISPCNT_MODE_SHIFT);
    REG32(REG_DISPCNT) = cnt & ~DISPCNT_MODE_MASK;
    PMi_MarkLCDOn();
}
