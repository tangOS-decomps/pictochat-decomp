// decomp: module=arm7 addr=0x022d32d0 name=WMSP_SetDCFData
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

// The request as the ARM9 posts it.
typedef struct WMSetDCFDataReq {
    u32 apiid;                      // 0x00
    u8 destAdr[WM_SIZE_BSSID];      // 0x04
    u8 pad[2];
    const void *sendData;           // 0x0c
    u32 sendSize;                   // 0x10
} WMSetDCFDataReq;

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

extern WlConfirm *WlReq_MaData(WlRequest *req, WlTxFrame *frame);

// Request handler: sends one DCF frame. Records the destination and data in
// the status block, builds the transmit descriptor (rate 0x14 when the rate
// setting is 2, else 0xa) and hands it to the WL driver (MA-DATA, 0x0100).
// Replies (0x12, 0) or (0x12, 1, 0x100, result).
void WMSP_SetDCFData(WMSetDCFDataReq *req)
{
    WMStatus *status = wmspW.status;
    WlTxFrame frame;
    u16 buf[0x100];
    WlConfirm *cfm;
    u16 *reply;

    FUN_037cb8b4(req->destAdr, status->dcf_destAdr, WM_SIZE_BSSID);
    status->dcf_sendData = req->sendData;
    status->dcf_sendSize = (u16)req->sendSize;
    status->dcf_sendFlag = TRUE;

    FUN_037cb774(0, &frame, sizeof(frame));
    frame.status = 0;
    frame.length = (u16)req->sendSize;
    frame.rate = (status->rate == 2) ? 0x14 : 0xa;
    FUN_037cb8b4(req->destAdr, frame.destMac, 6);
    FUN_037cb8b4(status->MacAddress, frame.srcMac, 6);
    frame.data = req->sendData;

    cfm = WlReq_MaData((WlRequest *)buf, &frame);

    reply = FUN_037d14bc();
    reply[0] = 0x12;
    if (cfm->resultCode == 0) {
        reply[1] = 0;
    } else {
        reply[1] = 1;
    }
    if (cfm->resultCode != 0) {
        reply[2] = 0x100;
        reply[3] = cfm->resultCode;
    }
    FUN_037d1464(reply);
}
