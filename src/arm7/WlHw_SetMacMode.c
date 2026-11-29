// decomp: module=arm7 addr=0x022d6f6c name=WlHw_SetMacMode
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// The work area is read through its fixed address rather than an extern: with
// an extern the pool order stays the same but mwcc swaps the two base registers.

extern void WlParam_SetPowerMgtMode(unsigned short value);

#define REG_W_MODE_WEP (*(volatile unsigned short *)0x04808006)

int WlHw_SetMacMode(unsigned short mode)
{
    if (mode > 3) {
        return 5;
    }
    WL_WORK->cfg.mode = mode;
    WL_WORK->mac.mode = mode;
    REG_W_MODE_WEP = (REG_W_MODE_WEP & 0xfff8) | mode;
    WlParam_SetPowerMgtMode(WL_WORK->mac.powerMgtMode);
    WL_WORK->cfg.flags |= 8;
    return 0;
}
