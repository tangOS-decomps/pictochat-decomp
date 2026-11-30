// decomp: module=arm7 addr=0x022ce3e8 name=WlParam_SendSetAll
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// The PARAM-SET-ALL request block this routine fills in (names from what is
// stored in each field).
typedef struct WlJoinReq {
    u8 unk00[0x10];
    u8 macAdrs[6];              // 0x10
    u16 kind;                   // 0x16
    u16 enableChannel;          // 0x18
    u16 unk1a;
    u16 mode;                   // 0x1c
    u16 rate;                   // 0x1e
    u16 wepMode;                // 0x20
    u16 wepKeyId;               // 0x22
    u8 wepKey[0x50];            // 0x24
    u16 unk74;                  // 0x74
    u16 unk76;                  // 0x76
    u16 unk78;                  // 0x78
    u16 unk7a;                  // 0x7a
    u8 unk7c[8];                // 0x7c
    u8 unk84[0x18];             // 0x84
    u16 preamble;               // 0x9c
    u16 wepFlag;                // 0x9e
} WlJoinReq;

typedef struct WlReply {
    u16 command;
    u16 length;
    u16 code;
    u16 status;
} WlReply;

extern u16 *WlReq_ParamSetAll(WlJoinReq *req);

// Loads the WL driver's whole parameter set (WL request 0x0200) from the
// status block: this console's MAC, enabled channels, rate, mode, WEP mode,
// key id and key (when WEP is on), preamble. On failure the ARM9 gets
// (command, 1, 0x200, result) and 0 is returned.
int WlParam_SendSetAll(int command, WlJoinReq *req)
{
    WMStatus *status = wmspW.status;
    u16 *result;
    u16 code;
    WlReply *reply;

    FUN_037cb8b4(status->MacAddress, req->macAdrs, 6);
    req->kind = 7;
    req->enableChannel = status->enableChannel;
    req->rate = status->rate;
    req->mode = status->mode;
    if (status->wep_flag == FALSE) {
        req->wepMode = 0;
        req->wepKeyId = 0;
        FUN_037cb774(0, req->wepKey, 0x50);
        req->wepFlag = 0;
    } else {
        req->wepMode = status->wepMode;
        req->wepKeyId = status->wepKeyId;
        FUN_037cb8b4(status->wepKey, req->wepKey, 0x50);
        req->wepFlag = 1;
    }
    req->unk74 = 1;
    req->unk76 = 1;
    req->unk78 = (status->mode == 1) ? 0 : 0x10;
    req->unk7a = 0xa;
    if (command == 0x26) {
        FUN_037cb774(0, req->unk7c, 0x20);
    } else {
        FUN_037cb774(0, req->unk7c, 8);
        FUN_037cb774(0xffff, req->unk84, 0x18);
    }
    req->preamble = status->preamble;

    result = WlReq_ParamSetAll(req);
    code = result[2];
    if (code == 0) {
        return 1;
    }
    reply = FUN_037d14bc();
    reply->command = (u16)command;
    reply->length = 1;
    reply->code = 0x200;
    reply->status = code;
    FUN_037d1464(reply);
    return 0;
}
