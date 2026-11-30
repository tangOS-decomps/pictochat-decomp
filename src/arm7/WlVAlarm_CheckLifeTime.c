// decomp: module=arm7 addr=0x022d3ebc name=WlVAlarm_CheckLifeTime
// flags: -O4,s -noThumb
//
// MP life-time watchdog, run from the V-alarm while MP is running.
//
// After re-arming the V-alarm it checks the 64-bit deadline pair:
// mp_lifeTimeTick is the timeout length and mp_lastRecvTick[0] the stamp of the
// last frame from the parent, both zero when no deadline is armed. Once
// (now | 1) - stamp exceeds the timeout the stamp is disarmed and request 0x25
// is posted to the API request queue; if no request slot was free or the post
// failed, a {0x80, 8, 0x16, 0x25} event is raised instead. Every other path
// (no deadline armed, or the deadline not yet reached) falls through to the
// shared WMSP_PostVAlarmMP.
//
// `now | 1` really is an OR into the low word only - mwcc spells the high half
// as `orr lr, r1, #0`, which is the 64-bit form of the same expression.
#include "include/wm_sp_arm7.h"

void WlVAlarm_CheckLifeTime(void)
{
    WMStatus *status = wmspW.status;

    if (status->mp_flag != 1) {
        return;
    }

    FUN_037cb0b8(&wmspVAlarm, 0xc8, 0x107, FUN_02306f48, (void *)1);

    if (status->mp_lifeTimeTick != 0) {
        OSTick now = FUN_037caa3c() | 1;

        if (status->mp_lastRecvTick[0] != 0 && now - status->mp_lastRecvTick[0] > status->mp_lifeTimeTick) {
            WMRequestSlot *req;
            int ok;

            status->mp_lastRecvTick[0] = 0;
            req = FUN_022ce718();
            if (req == NULL) {
                ok = 0;
            } else {
                req->apiid = 0x25;
                req->arg[0] = 0;
                req->arg[1] = 0x8001;
                ok = FUN_037c9e90(&wmspW.requestQ, req, 0);
            }
            if (ok == 0) {
                u16 *ind = FUN_037d14bc();

                ind[0] = 0x80;
                ind[1] = 8;
                ind[2] = 0x16;
                ind[3] = 0x25;
                FUN_037d1464(ind);
            }
            return;
        }
    }

    WMSP_PostVAlarmMP();
}
