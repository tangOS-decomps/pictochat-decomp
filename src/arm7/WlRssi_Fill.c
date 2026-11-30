// decomp: module=arm7 addr=0x022ce57c name=WlRssi_Fill
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Fills the 32-entry RSSI ring with one value and rewinds its index.

#pragma opt_strength_reduction off

void WlRssi_Fill(u8 rssi)
{
    int i;
    for (i = 0; i < 0x20; i++) {
        wmspW.rssiHistory[i] = rssi;
    }
    wmspW.rssiIndex = 0;
}
