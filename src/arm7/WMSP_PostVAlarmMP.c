// decomp: module=arm7 addr=0x022d40d8 name=WMSP_PostVAlarmMP
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Queues request 0x1c (the MP step the V-alarm drives) unless one is already
// queued: valarm_queuedFlag is tested and set under the interrupt lock. If no
// request slot is free or the post fails, the flag is rolled back and (when
// the ARM9 buffer is set up) the ARM9 gets the error reply
// {0x80, 8, 0x16, 0x1c}.
//
// NOTE: verify with --size 0xb0, not 0xa8 - the stated bound excludes this
// function's own two trailing pool words.
void WMSP_PostVAlarmMP(void)
{
    WMSPWork *w = &wmspW;
    WMStatus *status = wmspW.status;
    u32 state;
    WMRequestSlot *req;
    int r;

    state = FUN_037cb520();
    if (status->valarm_queuedFlag == 1) {
        FUN_037cb534(state);
        return;
    }
    status->valarm_queuedFlag = 1;
    FUN_037cb534(state);

    req = FUN_022ce718();
    if (req != NULL) {
        req->apiid = 0x1c;
        r = FUN_037c9e90(&w->requestQ, req, 0);
    } else {
        r = 0;
    }

    if (r == 0) {
        status->valarm_queuedFlag = 0;
        if (w->wm7buf != NULL) {
            u16 *ind = FUN_037d14bc();
            ind[0] = 0x80;
            ind[1] = 8;
            ind[2] = 0x16;
            ind[3] = 0x1c;
            FUN_037d1464(ind);
        }
    }
}
