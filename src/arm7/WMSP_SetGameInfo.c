// decomp: module=arm7 addr=0x022d3624 name=WMSP_SetGameInfo
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern void WlBeacon_SetGameInfo(void *dst, void *src);
extern WlConfirm *WlReq_SetGameInfo(void *dst, u16 len, void *src);

// Request handler (API 0x18): copies the new game info and the attribute
// flags into pparam, rebuilds the beacon's game info element and hands it to
// the WL driver (parameter 0x0245). The reply carries the WL result on
// failure.
void WMSP_SetGameInfo(void *msg)
{
    u32 *req = (u32 *)msg;
    u8 buf[0x200];
    u8 elem[0x80];
    WMStatus *status = wmspW.status;
    WlConfirm *res;
    WMCallback *ind;
    u8 attr;

    status->pparam.userGameInfo = (void *)req[1];
    status->pparam.userGameInfoLength = (u16)req[2];
    status->pparam.ggid = req[3];
    status->pparam.tgid = (u16)req[4];
    attr = (u8)req[5];
    status->pparam.entryFlag = (attr & 1) ? 1 : 0;
    status->pparam.multiBootFlag = (attr & 2) ? 1 : 0;
    status->pparam.KS_Flag = (attr & 4) ? 1 : 0;
    status->pparam.CS_Flag = (attr & 8) ? 1 : 0;

    WlBeacon_SetGameInfo(elem, &status->pparam);
    res = WlReq_SetGameInfo(buf, (u16)(status->pparam.userGameInfoLength + 0x10), elem);

    ind = FUN_037d14bc();
    ind->apiid = 0x18;
    if (res->resultCode == 0) {
        ind->errcode = 0;
    } else {
        ind->errcode = 1;
    }
    if (res->resultCode != 0) {
        ind->wlCmdID = 0x245;
        ind->wlResult = res->resultCode;
    }
    FUN_037d1464(ind);
}
