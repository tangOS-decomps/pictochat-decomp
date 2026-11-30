// decomp: module=arm7 addr=0x022d0edc name=WMSP_End
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

// Request handler (type 2): shuts the wireless hardware down. Refused with
// reason 3 unless the state is WM_STATE_IDLE; otherwise sends WL request
// 0x0301 and either reports the result it returned (reason 1, command 0x301)
// or tears down and answers with reason 0.
// Verify with size 0xb0, not 0xac - the stated size excludes the trailing
// pool word.
void WMSP_End(void)
{
    u8 buf[0x200];
    WMStatus *status = wmspW.status;
    u16 *msg;
    u16 result;

    if (status->state != WM_STATE_IDLE) {
        msg = FUN_037d14bc();
        msg[0] = 2;
        msg[1] = 3;
        FUN_037d1464(msg);
    } else {
        result = FUN_022d08bc((WlRequest *)buf)->resultCode;
        if (result != 0) {
            u16 type = 2;
            u16 reason = 1;

            msg = FUN_037d14bc();
            msg[0] = type;
            msg[1] = reason;
            msg[2] = reason + 0x300;
            msg[3] = result;
            FUN_037d1464(msg);
        } else {
            status->state = WM_STATE_STOP;
            FUN_022d0f8c(1);
            status->state = WM_STATE_READY;
            msg = FUN_037d14bc();
            msg[0] = 2;
            msg[1] = 0;
            FUN_037d1464(msg);
        }
    }
}
