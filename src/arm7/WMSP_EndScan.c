// decomp: module=arm7 addr=0x022d1e04 name=WMSP_EndScan
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlConnState {
    unsigned short state;           /* +0x000 */
    unsigned char unk002[0x1ec];
    unsigned short preamble;        /* +0x1ee */
} WlConnState;

typedef struct WlManagerConn {
    unsigned char unk000[0x550];
    WlConnState *conn;              /* +0x550 */
} WlManagerConn;

extern WlManagerConn G_023190dc;

extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(unsigned short *reply);
extern WlConfirm *FUN_022d08d4(WlRequest *req);
extern WlConfirm *WlReq_SetParam020e(WlRequest *req, unsigned short value);
extern void WMSP_ReplyEndScanError(unsigned short code, unsigned short result);

void WMSP_EndScan(void)
{
    unsigned short buf[0x100];
    WlRequest *req = (WlRequest *)buf;
    WlConnState *conn = G_023190dc.conn;
    unsigned short *reply;
    unsigned short result;

    if (conn->state != 5) {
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
    conn->state = 2;

    if (conn->preamble == 0) {
        result = WlReq_SetParam020e(req, 1)->resultCode;
        if (result != 0) {
            WMSP_ReplyEndScanError(0x20e, result);
            return;
        }
        conn->preamble = 1;
    }

    reply = FUN_037d14bc();
    reply[0] = 0xb;
    reply[1] = 0;
    FUN_037d1464(reply);
}
