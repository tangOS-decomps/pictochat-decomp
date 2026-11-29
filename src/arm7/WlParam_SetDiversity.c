// decomp: module=arm7 addr=0x022d7444 name=WlParam_SetDiversity
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Flag setter in the WlParam_SetBeaconSendRecvInd family for the bit word at work+0x33a:
// select 0 copies value into bit 5, select 1 (only allowed in mode 1) clears
// it; bit 4 records select, and W register 0x290 gets bit5 ^ bit3.

#define REG_W_0290 (*(volatile unsigned short *)0x04808290)

int WlParam_SetDiversity(unsigned int select, unsigned int value)
{
    if (select > 1 || value > 1) {
        return 5;
    }
    switch (select) {
    case 0:
        WL_WORK->cfg.diversityAntenna = value;
        break;
    case 1:
        if (WL_WORK->cfg.mode != 1) {
            return 0xb;
        }
        WL_WORK->cfg.diversityAntenna = 0;
        break;
    }
    WL_WORK->cfg.diversity = select;
    REG_W_0290 = WL_WORK->cfg.diversityAntenna ^ WL_WORK->cfg.mainAntenna;
    return 0;
}
