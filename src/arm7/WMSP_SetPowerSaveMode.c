// decomp: module=arm7 addr=0x022d6808 name=WMSP_SetPowerSaveMode
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

// Transmit descriptor handed to the MA-DATA request.
typedef struct WlTxFrame {
    u16 status;                     // 0x00
    u16 unk02[2];
    u16 length;                     // 0x06
    u16 unk08[3];
    u8 rate;                        // 0x0e
    u8 unk0f[9];
    u8 destMac[6];                  // 0x18
    u8 srcMac[6];                   // 0x1e
    u8 unk24[8];
    const void *data;               // 0x2c
} WlTxFrame;

extern WlConfirm *WlReq_MlmePowerMgt(void *buf, u16 pwrMgtMode, u16 wakeUp, u16 receiveDtims);
extern WlConfirm *WlReq_MaData(void *buf, WlTxFrame *frame);

// Request handler (API 0x28), DCF child only: switches the WL power
// management mode (MLME-POWERMGT, request 1), then sends an empty data frame
// to the parent so it learns the new state; that frame's failure is reported
// under command 0x100.
void WMSP_SetPowerSaveMode(void *msg)
{
    u32 *req = (u32 *)msg;
    u8 buf[0x200];
    WlTxFrame frame;
    u8 *wlBuf = buf;
    WMStatus *status = wmspW.status;
    WMCallback *ind;
    WlConfirm *res;
    WMStatus *st;

    ind = FUN_037d14bc();
    ind->apiid = 0x28;
    if (status->state != WM_STATE_DCF_CHILD) {
        ind->errcode = 3;
        FUN_037d1464(ind);
        return;
    }

    res = WlReq_MlmePowerMgt(wlBuf, (u16)(req[1] == 1 ? 1 : 0), 0, 1);
    if (res->resultCode != 0) {
        ind->errcode = 1;
        ind->wlCmdID = 1;
        ind->wlResult = res->resultCode;
        FUN_037d1464(ind);
        return;
    }

    st = wmspW.status;
    FUN_037cb8b4(st->parentMacAddress, st->dcf_destAdr, WM_SIZE_BSSID);
    st->dcf_sendData = buf;
    st->dcf_sendSize = 0;
    st->dcf_sendFlag = TRUE;

    FUN_037cb774(0, &frame, sizeof(frame));
    frame.status = 0;
    frame.length = 0;
    frame.rate = (st->rate == 2) ? 0x14 : 0xa;
    FUN_037cb8b4(st->parentMacAddress, frame.destMac, 6);
    FUN_037cb8b4(st->MacAddress, frame.srcMac, 6);
    frame.data = buf;

    res = WlReq_MaData(buf, &frame);
    if (res->resultCode != 0) {
        ind->errcode = 1;
        ind->wlCmdID = 0x100;
        ind->wlResult = res->resultCode;
        FUN_037d1464(ind);
    } else {
        ind->errcode = 0;
        FUN_037d1464(ind);
    }
}
