// decomp: module=arm7 addr=0x022d1e04 name=WMSP_EndScan
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern WlConfirm *WlReq_SetParam020e(WlRequest *req, u16 value);

// Request handler: leaves WM_STATE_SCAN for WM_STATE_IDLE (WL request
// 0x0302), then puts the preamble back to long (WL parameter 0x020e) if the
// scan had switched it to short.
void WMSP_EndScan(void)
{
    u16 buf[0x100];
    WlRequest *req = (WlRequest *)buf;
    WMStatus *status = wmspW.status;
    u16 *reply;
    u16 result;

    if (status->state != WM_STATE_SCAN) {
        reply = FUN_037d14bc();
        reply[0] = 0xb;
        reply[1] = 3;
        FUN_037d1464(reply);
        return;
    }

    result = FUN_022d08d4(req)->resultCode;
    if (result != 0) {
        WMSP_ReplyEndScanError(0x302, result);
        return;
    }
    status->state = WM_STATE_IDLE;

    if (status->preamble == 0) {
        result = WlReq_SetParam020e(req, 1)->resultCode;
        if (result != 0) {
            WMSP_ReplyEndScanError(0x20e, result);
            return;
        }
        status->preamble = 1;
    }

    reply = FUN_037d14bc();
    reply[0] = 0xb;
    reply[1] = 0;
    FUN_037d1464(reply);
}
