// decomp: module=arm7 addr=0x022d60b0 name=WMSP_PowerOn
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Request handler: powers the wireless hardware up. Refused with (5, 3)
// unless the state is WM_STATE_STOP; when WMSP_InitWlDevice fails the reply
// is (5, 1, stage, status), otherwise the state moves to WM_STATE_IDLE and
// the reply is (5, 0).
void WMSP_PowerOn(void)
{
    u16 stage;
    u16 result;
    WMStatus *status = wmspW.status;
    u16 *ind;

    if (status->state != WM_STATE_STOP) {
        ind = FUN_037d14bc();
        ind[0] = 5;
        ind[1] = 3;
        FUN_037d1464(ind);
    } else if (WMSP_InitWlDevice(&stage, &result) == 0) {
        ind = FUN_037d14bc();
        ind[0] = 5;
        ind[1] = 1;
        ind[2] = stage;
        ind[3] = result;
        FUN_037d1464(ind);
    } else {
        status->state = WM_STATE_IDLE;
        ind = FUN_037d14bc();
        ind[0] = 5;
        ind[1] = 0;
        FUN_037d1464(ind);
    }
}
