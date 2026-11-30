// decomp: module=arm7 addr=0x022d408c name=WlVAlarm_ParentMP
// flags: -O4,s -noThumb
//
// Parent-mode V-alarm handler armed by WMSP_SetVAlarm: while MP is running it
// re-arms the WM V-alarm for line 0xcb and queues the next MP exchange
// through WMSP_PostVAlarmMP.
#include "include/wm_sp_arm7.h"

void WlVAlarm_ParentMP(void)
{
    if (wmspW.status->mp_flag == 1) {
        FUN_037cb0b8(&wmspVAlarm, 0xcb, 0x107, FUN_02307284, (void *)3);
        WMSP_PostVAlarmMP();
    }
}
