// decomp: module=arm7 addr=0x022d4188 name=WMSP_VAlarmMP
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Request handler (API 0x1c), queued once a frame by WMSP_PostVAlarmMP.
// Clears valarm_queuedFlag, feeds the frame's RSSI into the average every
// rssiCounter frames, then on a parent tops up mp_count by mp_current_freq
// (capped at 0x100) and starts an exchange when one is due; a child instead
// kicks its queued send if the send queue is idle.
void WMSP_VAlarmMP(void *msg)
{
    WMStatus *status = wmspW.status;
    u32 state;
    int start;

    status->valarm_queuedFlag = 0;
    status->mp_newFrameFlag = 1;

    status->rssiCounter--;
    if (status->rssiCounter == 0) {
        if (status->minRssi == 0xffff) {
            status->minRssi = 4;
        }
        WlRssi_Push((u8)status->minRssi);
        status->linkLevel = WlRssi_GetAverage();
        status->minRssi = 0xffff;
        status->rssiCounter = 1;
    }

    if (status->state == WM_STATE_MP_PARENT) {
        int idle;

        state = FUN_037cb520();
        if (status->child_bitmap == 0) {
            status->mp_count = 0;
            FUN_037cb534(state);
            return;
        }

        idle = 1;
        if (status->mp_count > 0 && status->mp_limitCount > 0) {
            idle = 0;
        }
        if (status->mp_count < 0) {
            status->mp_count = 0;
        }
        status->mp_count += (s16)status->mp_current_freq;
        if (status->mp_count > 0x100) {
            status->mp_count = 0x100;
        }
        status->mp_limitCount = status->mp_current_maxFreq;

        if (idle && status->mp_count > 0 && status->mp_limitCount > 0) {
            start = 1;
        } else {
            start = 0;
        }
        FUN_037cb534(state);

        if (start) {
            FUN_022d4968(0xffff);
        }

        if (status->mp_current_minPollBmpMode == 1) {
            status->mp_pingCounter--;
            if (status->mp_pingCounter == 0) {
                status->mp_pingFlag = 1;
                status->mp_pingCounter = 60;
            }
        }
    } else if (status->state == WM_STATE_MP_CHILD) {
        start = 0;
        state = FUN_037cb520();
        if (status->sendQueueInUse != TRUE) {
            status->mp_vsyncFlag = 0;
            start = 1;
        }
        FUN_037cb534(state);

        if (start == 1) {
            FUN_022d4470();
        }
    }
}
