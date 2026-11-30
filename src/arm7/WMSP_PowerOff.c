// decomp: module=arm7 addr=0x022d6368 name=WMSP_PowerOff
// flags: -O4,s -noThumb
// size: 0xac - the nominal 0xa8 excludes the trailing pool word.
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

// Request handler: powers the wireless hardware down. Refused with (6, 3)
// unless the state is WM_STATE_IDLE. Otherwise sends WL request 0x0301; if
// that fails the reply is (6, 1, 0x301, result), else the state drops to
// WM_STATE_STOP and the reply is (6, 0).
void WMSP_PowerOff(void)
{
    u8 buf[0x200];
    WMStatus *status;
    WlConfirm *cf;
    u16 *msg;

    status = wmspW.status;
    if (status->state != WM_STATE_IDLE) {
        msg = FUN_037d14bc();
        msg[0] = 6;
        msg[1] = 3;
        FUN_037d1464(msg);
        return;
    }

    cf = FUN_022d08bc((WlRequest *)buf);
    if (cf->resultCode != 0) {
        msg = FUN_037d14bc();
        msg[0] = 6;
        msg[1] = 1;
        msg[2] = 0x301;
        msg[3] = cf->resultCode;
        FUN_037d1464(msg);
    } else {
        status->state = WM_STATE_STOP;
        msg = FUN_037d14bc();
        msg[0] = 6;
        msg[1] = 0;
        FUN_037d1464(msg);
    }
}
