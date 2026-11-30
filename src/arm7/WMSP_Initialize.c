// decomp: module=arm7 addr=0x022d0a2c name=WMSP_Initialize
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Request handler: like WMSP_Enable (takes the ARM9's WMArm7Buf, WMStatus and
// FIFO buffer and runs WMSP_InitStatus), then also powers the wireless
// hardware up. Replies (0, 1, stage, result) when that fails, otherwise moves
// to WM_STATE_IDLE and replies (0, 0).
void WMSP_Initialize(void *msg)
{
    u32 *req = (u32 *)msg;
    WMArm7Buf *buf = (WMArm7Buf *)req[1];
    u16 stage;
    u16 result;
    u16 *reply;

    WMStatus *status;

    wmspW.wm7buf = buf;
    status = (WMStatus *)req[2];
    wmspW.status = status;
    buf->status = status;
    buf->fifo7to9 = (u32 *)req[3];
    WMSP_InitStatus(req[4]);

    if (WMSP_InitWlDevice(&stage, &result) == 0) {
        reply = FUN_037d14bc();
        reply[0] = 0;
        reply[1] = 1;
        reply[2] = stage;
        reply[3] = result;
        FUN_037d1464(reply);
    } else {
        buf->status->state = WM_STATE_IDLE;
        reply = FUN_037d14bc();
        reply[0] = 0;
        reply[1] = 0;
        FUN_037d1464(reply);
    }
}
