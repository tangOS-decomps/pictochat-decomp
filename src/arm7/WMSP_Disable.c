// decomp: module=arm7 addr=0x022d6048 name=WMSP_Disable
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Shuts the work area down. If the state is still WM_STATE_STOP (1) the
// teardown is performed and a type-4/0 reply goes to the ARM9; otherwise the
// request is refused with a type-4/3 reply.
// Verify with size 0x68, not 0x64 - the stated size excludes the trailing
// pool word.
void WMSP_Disable(void)
{
    WMStatus *status = wmspW.status;
    u16 *msg;

    if (status->state != WM_STATE_STOP) {
        msg = FUN_037d14bc();
        msg[0] = 4;
        msg[1] = 3;
        FUN_037d1464(msg);
    } else {
        FUN_022d0f8c(1);
        status->state = WM_STATE_READY;
        msg = FUN_037d14bc();
        msg[0] = 4;
        msg[1] = 0;
        FUN_037d1464(msg);
    }
}
