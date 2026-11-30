// decomp: module=arm7 addr=0x022d3c98 name=WlVAlarm_SyncToBeacon
// flags: -O4,s -noThumb
//
// Called when the shared stamp at 0x0380fff0 may have changed. On a new stamp
// it converts it to microseconds (<< 6), reads the wireless microsecond counter
// (lo/hi/lo re-read so a carry between the halves is caught), corrects it for
// the lines left in this frame, and steps the stamp forward by 0x414b us up to
// 29 times until it passes "now"; the gap (0 if none or over 0x400e) goes into
// status->v_remain. Then it re-arms the WM V-alarm: a wide gap waits for line
// 0xd0, a small one uses the child's V-count line.
#include "include/wm_sp_arm7.h"

#define WL_SHARED_STAMP (*(volatile unsigned short *)0x0380fff0)
#define REG_W_US_LO  (*(volatile unsigned short *)0x048080f8)
#define REG_W_US_HI  (*(volatile unsigned short *)0x048080fa)

void WlVAlarm_SyncToBeacon(void)
{
    WMStatus *status = wmspW.status;
    unsigned int stamp = WL_SHARED_STAMP;

    status->v_tsf = stamp;
    if (status->v_tsf_bak != stamp) {
        WMStatus *s;
        int i;
        unsigned short hi;
        unsigned short lo;
        unsigned int now;
        unsigned short lo2;

        status->v_tsf_bak = stamp;
        s = wmspW.status;
        s->v_tsf <<= 6;

        lo = REG_W_US_LO;
        hi = REG_W_US_HI;
        lo2 = REG_W_US_LO;
        if (lo > lo2) {
            hi = REG_W_US_HI;
        }
        now = ((((unsigned int)(lo2 | (hi << 16)) & 0x3fffc0) << 1) + (0x107 - reg_GX_VCOUNT) * 127) >> 1 & 0x3fffc0;

        if (s->v_tsf > now) {
            s->v_remain = 0;
        } else {
            for (i = 1; i < 30; i++) {
                s->v_tsf += 0x414b;
                if (s->v_tsf > now) {
                    s->v_remain = s->v_tsf - now;
                    if (s->v_remain > 0x400e) {
                        s->v_remain = 0;
                    }
                    goto done;
                }
            }
            s->v_remain = 0;
        }
    }
done:
    if (status->v_remain > 0x7f) {
        FUN_037cb0b8(&wmspVAlarm, 0xd0, 0x107, FUN_023070ac, (void *)2);
    } else {
        status->VSyncFlag = TRUE;
        FUN_037cb0b8(&wmspVAlarm, status->mp_childVCount, 0x107, FUN_0230716c, (void *)4);
    }
}
