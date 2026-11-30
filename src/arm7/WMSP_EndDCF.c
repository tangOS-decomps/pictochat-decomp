// decomp: module=arm7 addr=0x022d33c8 name=WMSP_EndDCF
// flags: -O4,s -noThumb
// NOTE: verify with --size 0xbc, not the nominal 0xb8 - the stated size
// excludes this function's own trailing pool word.
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern WlConfirm *WlReq_MaClrData(void *frame, int cmd);

// Request handler: ends DCF. Only legal in WM_STATE_DCF_CHILD; otherwise it
// replies (0x13, 3). Otherwise it clears dcf_flag, goes back to
// WM_STATE_CHILD and flushes the WL send buffer (MA-CLRDATA, 0x0104) using a
// 0x200-byte scratch request on the stack. A failure is reported as
// (0x13, 1, 0x104, result); success as (0x13, 0).
void WMSP_EndDCF(void)
{
    u8 frame[0x200];
    WMStatus *status = wmspW.status;
    u32 state = FUN_037cb520();
    u16 *ind;
    u16 result;

    if (status->state != WM_STATE_DCF_CHILD) {
        FUN_037cb534(state);
        ind = FUN_037d14bc();
        ind[0] = 0x13;
        ind[1] = 3;
        FUN_037d1464(ind);
    } else {
        status->dcf_flag = FALSE;
        status->state = WM_STATE_CHILD;
        FUN_037cb534(state);

        result = WlReq_MaClrData(frame, 7)->resultCode;
        if (result != 0) {
            ind = FUN_037d14bc();
            ind[0] = 0x13;
            ind[1] = 1;
            ind[2] = 0x104;
            ind[3] = result;
            FUN_037d1464(ind);
        } else {
            ind = FUN_037d14bc();
            ind[0] = 0x13;
            ind[1] = 0;
            FUN_037d1464(ind);
        }
    }
}
