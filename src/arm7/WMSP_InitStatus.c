// decomp: module=arm7 addr=0x022d5e9c name=WMSP_InitStatus
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// (Re)initialises the status block published by WMSP_Enable: stops MP if it
// is still running, resets the flags and the MP parameters (copying them into
// the mp_current_* set), clears the WEP key, the MP sizes and the V-alarm
// timing, marks all request slots free, resets the port sequence numbers,
// creates the alarms, the send queue mutex and the V-alarm, and finally
// moves to WM_STATE_STOP. Bit 1 of `flags` skips FUN_022d0f8c(0xf).
// Verify with size 0x1ac, not 0x1a0 - the stated size excludes this
// function's own three trailing pool words.
void WMSP_InitStatus(int flags)
{
    // Declaration order is load-bearing: it is what colours buf/wasRunning/
    // state into r4/r5/r6 and leaves r7 for the status pointer.
    WMArm7Buf *buf;
    int wasRunning = 0;
    u32 state;
    WMStatus *status;
    int i;

    status = wmspW.status;
    buf = wmspW.wm7buf;
    state = FUN_037cb520();

    if (status->mp_flag == 1) {
        status->mp_flag = 0;
        wasRunning = 1;
        WMSP_CancelVAlarm();
        FUN_022ce658();
    }

    status->child_bitmap = 0;
    status->mp_readyBitmap = 0;
    status->ks_flag = FALSE;
    status->dcf_flag = FALSE;
    status->VSyncFlag = FALSE;
    status->valarm_queuedFlag = 0;
    status->beaconIndicateFlag = 0;
    status->mp_minFreq = 1;
    status->mp_freq = 1;
    status->mp_maxFreq = 6;
    status->mp_defaultRetryCount = 0;
    status->mp_minPollBmpMode = 0;
    status->mp_singlePacketMode = 0;
    status->mp_ignoreFatalErrorMode = 0;
    status->mp_ignoreSizePrecheckMode = 0;
    status->mp_current_minFreq = status->mp_minFreq;
    status->mp_current_freq = status->mp_freq;
    status->mp_current_maxFreq = status->mp_maxFreq;
    status->mp_current_defaultRetryCount = status->mp_defaultRetryCount;
    status->mp_current_minPollBmpMode = status->mp_minPollBmpMode;
    status->mp_current_singlePacketMode = status->mp_singlePacketMode;
    status->mp_current_ignoreFatalErrorMode = status->mp_ignoreFatalErrorMode;
    status->wep_flag = FALSE;
    status->wepMode = 0;
    FUN_037cb820(status->wepKey, 0, WM_SIZE_WEPKEY);
    FUN_022ce784();

    status->mp_parentVCount = 0x104;
    status->mp_childVCount = 0xf0;
    status->mp_parentInterval = 1000;
    status->mp_childInterval = 0;
    status->mp_parentIntervalTick = 0x20b;
    status->mp_childIntervalTick = 0;
    status->pwrMgtMode = 0;
    status->preamble = 1;
    status->miscFlags = flags;
    FUN_037cb534(state);

    if (wasRunning != 0) {
        WMSP_CleanSendQueue(0xffff);
    }

    for (i = 0; i < WM_REQUEST_SLOT_NUM; i++) {
        buf->requestBuf[i].apiid = WM_REQUEST_SLOT_FREE;
    }

    FUN_037cb774(1, status->portSeqNo, sizeof(status->portSeqNo));
    FUN_022cfcd8();
    FUN_037ca02c(&status->sendQueueMutex);
    WMSP_InitVAlarm();

    if ((flags & 2) == 0) {
        FUN_022d0f8c(0xf);
    }

    status->state = WM_STATE_STOP;
}
