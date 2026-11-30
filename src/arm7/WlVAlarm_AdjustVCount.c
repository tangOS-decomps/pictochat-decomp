// decomp: module=arm7 addr=0x022d3dfc name=WlVAlarm_AdjustVCount
// flags: -O4,s -noThumb
//
// Beacon/V-blank clock skew corrector. While the scanline counter is inside
// the 0xd0..0xd1 window it drains the accumulated tick debt (status->v_remain)
// in units of 63, pulls REG_VCOUNT back by however many units it drained, and
// clears VSyncFlag once the debt is still at/over the 0x7f threshold. Then it
// re-arms the WM V-alarm on the child's V-count line.
#include "include/wm_sp_arm7.h"

void WlVAlarm_AdjustVCount(void)
{
    int i;
    int vc = reg_GX_VCOUNT;
    WMStatus *status = wmspW.status;
    // The ROM reloads v_remain at every read, so it is read through a
    // volatile pointer here (WlVAlarm_SyncToBeacon needs the plain field).
    vu32 *remain = &status->v_remain;

    if (vc >= 0xd0 && vc < 0xd2 && *remain >= 0x7f) {
        for (i = 1; i < 7; i++) {
            if (*remain < (u32)(i * 63 + 0x7f)) {
                break;
            }
        }
        reg_GX_VCOUNT = (u16)(vc + (1 - i));
        *remain -= i * 63;
    }

    if (*remain >= 0x7f) {
        status->VSyncFlag = FALSE;
    }

    FUN_037cb0b8(&wmspVAlarm, status->mp_childVCount, 0x107, FUN_0230716c, (void *)4);
}
