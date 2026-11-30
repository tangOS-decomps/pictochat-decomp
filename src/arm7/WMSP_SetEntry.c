// decomp: module=arm7 addr=0x022d5d10 name=WMSP_SetEntry
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern void WlBeacon_SetGameInfo(void *dst, void *src);
extern WlConfirm *WlReq_SetGameInfo(void *dst, u16 len, void *src);

// Request handler: sets pparam.entryFlag (whether children may join) from the
// request, rebuilds the beacon's game info from pparam and hands it to the WL
// driver (parameter 0x0245). Replies type 0x21: (0x21, 0) on success,
// (0x21, 1, 0x245, result) on failure.
void WMSP_SetEntry(void *msg)
{
    u32 *req = (u32 *)msg;
    u8 buf[0x200];
    u8 gameInfo[0x80];
    WMStatus *status = wmspW.status;
    WlConfirm *cf;
    u16 *reply;

    status->pparam.entryFlag = (u16)req[1];
    WlBeacon_SetGameInfo(gameInfo, &status->pparam);
    cf = WlReq_SetGameInfo(buf, (u16)(status->pparam.userGameInfoLength + 0x10), gameInfo);

    reply = FUN_037d14bc();
    reply[0] = 0x21;
    if (cf->resultCode == 0) {
        reply[1] = 0;
    } else {
        reply[1] = 1;
        reply[2] = 0x245;
        reply[3] = cf->resultCode;
    }
    FUN_037d1464(reply);
}
