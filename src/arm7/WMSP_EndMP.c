// decomp: module=arm7 addr=0x022d30f4 name=WMSP_EndMP
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern WlConfirm *WlReq_SetParam0216(void *buf, u16 a);
extern WlConfirm *WlReq_MaClrData(void *frame, int cmd);

// Request handler: ends MP, from WM_STATE_MP_PARENT / WM_STATE_MP_CHILD back
// to WM_STATE_PARENT / WM_STATE_CHILD. Any other state is rejected straight
// away with (0x10, 3). Under the interrupt lock it clears mp_flag, cancels
// the V-alarm and restores the thread priorities; then it sets WL parameter
// 0x0216 to 0 and flushes the WL send buffer (MA-CLRDATA, 0x0104) through a
// 0x200-byte scratch request. A failure of either aborts with
// WMSP_ReplyEndMPError instead of the (0x10, 0) reply. If MP was running,
// the send queue is emptied too.
// NOTE: verify with --size 0x11c, not funcs.json's 0x110 - the stated size
// excludes this function's own trailing pool words.
void WMSP_EndMP(void)
{
    u16 buf[0x100];
    int wasRunning = 0;
    u32 state;
    WMStatus *status;
    u16 *ind;
    u16 st;
    u16 result;

    status = wmspW.status;
    if (status->state != WM_STATE_MP_PARENT && status->state != WM_STATE_MP_CHILD) {
        ind = FUN_037d14bc();
        ind[0] = 0x10;
        ind[1] = 3;
        FUN_037d1464(ind);
        return;
    }

    state = FUN_037cb520();
    if (status->mp_flag == 1) {
        wasRunning = 1;
    }
    status->mp_flag = 0;
    WMSP_CancelVAlarm();
    FUN_022ce658();

    st = status->state;
    if (st == WM_STATE_MP_CHILD) {
        status->state = WM_STATE_CHILD;
    } else if (st == WM_STATE_MP_PARENT) {
        status->state = WM_STATE_PARENT;
    }
    FUN_037cb534(state);

    result = WlReq_SetParam0216(buf, 0)->resultCode;
    if (result != 0) {
        WMSP_ReplyEndMPError(0x216, result);
        return;
    }

    result = WlReq_MaClrData(buf, 7)->resultCode;
    if (result != 0) {
        WMSP_ReplyEndMPError(0x104, result);
        return;
    }

    status->mp_setDataFlag = 0;
    if (wasRunning != 0) {
        WMSP_CleanSendQueue(0xffff);
    }

    ind = FUN_037d14bc();
    ind[0] = 0x10;
    ind[1] = 0;
    FUN_037d1464(ind);
}
