// decomp: module=arm7 addr=0x022d5e4c name=WMSP_Enable
// flags: -noThumb
#include "include/wm_sp_arm7.h"

// Request handler: takes the ARM9's buffers (WMArm7Buf, WMStatus and the
// ARM7-to-ARM9 FIFO buffer) from the request, links them, then hands the
// rest of the setup to WMSP_InitStatus and replies with type 3.
void WMSP_Enable(void *msg)
{
    u32 *req = (u32 *)msg;
    u16 *reply;
    WMStatus *status;
    WMArm7Buf *buf = (WMArm7Buf *)req[1];
    wmspW.wm7buf = buf;
    status = (WMStatus *)req[2];
    wmspW.status = status;
    buf->status = status;
    buf->fifo7to9 = (u32 *)req[3];
    WMSP_InitStatus(req[4]);
    reply = FUN_037d14bc();
    reply[0] = 3;
    reply[1] = 0;
    FUN_037d1464(reply);
}
