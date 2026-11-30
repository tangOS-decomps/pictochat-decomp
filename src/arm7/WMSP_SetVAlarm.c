// decomp: module=arm7 addr=0x022d3be8 name=WMSP_SetVAlarm
// flags: -O4,s -noThumb
//
// Re-arms the WM V-alarm for the current mode (status->mode): mode 1 and
// mode 2 (set by WMSP_MeasureChannel) each cancel a pending alarm and start it
// again with their own handler. The handlers live outside this image.
#include "include/wm_sp_arm7.h"

void WMSP_SetVAlarm(void)
{
    WMStatus *status = wmspW.status;
    OSVAlarm *alarm = &wmspVAlarm;

    if (status->mode == 1) {
        if (alarm->handler != NULL) {
            FUN_037cb258(alarm);
        }
        FUN_037cb0b8(&wmspVAlarm, 0xcb, 0x107, FUN_02307284, (void *)3);
    } else if (status->mode == 2) {
        status->VSyncFlag = FALSE;
        if (alarm->handler != NULL) {
            FUN_037cb258(alarm);
        }
        FUN_037cb0b8(&wmspVAlarm, 0xc8, 0x107, FUN_02306f48, (void *)1);
        status->v_remain = 0;
    }
}
