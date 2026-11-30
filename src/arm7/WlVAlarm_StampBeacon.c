// decomp: module=arm7 addr=0x022d3fd4 name=WlVAlarm_StampBeacon
// flags: -O4,s -noThumb
//
// Parent-side V-alarm handler. Once a second (60 calls, counted in
// status->v_count) it writes REG_VCOUNT back to itself while the line is
// inside 0xcb-0xd1. Every call it publishes the wireless microsecond counter,
// corrected for the lines already drawn, into the shared stamp at 0x0380fff0
// (in 64 us units) for WlVAlarm_SyncToBeacon, then re-arms the WM V-alarm on
// the parent's V-count line.
#include "include/wm_sp_arm7.h"

#define WL_SHARED_STAMP (*(volatile unsigned short *)0x0380fff0)
#define REG_W_US_LO  (*(volatile unsigned short *)0x048080f8)
#define REG_W_US_HI  (*(volatile unsigned short *)0x048080fa)

void WlVAlarm_StampBeacon(void)
{
    WMStatus *status = wmspW.status;
    int vcount;
    unsigned short lo;
    unsigned short hi;
    unsigned short lo2;

    if (status->v_count >= 60) {
        vcount = reg_GX_VCOUNT;
        if (vcount >= 0xcb && vcount < 0xd2) {
            reg_GX_VCOUNT = vcount;
            status->v_count = 0;
        }
    } else {
        status->v_count++;
    }

    vcount = reg_GX_VCOUNT;
    lo = REG_W_US_LO;
    hi = REG_W_US_HI;
    lo2 = REG_W_US_LO;
    if (lo > lo2) {
        hi = REG_W_US_HI;
    }
    WL_SHARED_STAMP = ((((unsigned int)(lo2 | (hi << 16))) << 1) - vcount * 127) >> 7;

    FUN_037cb0b8(&wmspVAlarm, status->mp_parentVCount, 0x107, FUN_0230733c, (void *)5);
}
