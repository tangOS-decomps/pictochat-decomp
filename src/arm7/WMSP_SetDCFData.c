// decomp: module=arm7 addr=0x022d32d0 name=WMSP_SetDCFData
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WlDcfConn {
    unsigned char unk000[0x18];
    unsigned int dcfPending;        /* +0x018 */
    unsigned char unk01c[0x86];
    unsigned char destMac[6];       /* +0x0a2 */
    const void *sendData;           /* +0x0a8 */
    unsigned short sendSize;        /* +0x0ac */
    unsigned char unk0ae[0x32];
    unsigned char myMac[6];         /* +0x0e0 */
    unsigned char unk0e6[0x106];
    unsigned short mode;            /* +0x1ec */
} WlDcfConn;

typedef struct WlManagerDcf {
    unsigned char unk000[0x550];
    WlDcfConn *conn;                /* +0x550 */
} WlManagerDcf;

typedef struct WlSetDcfDataMsg {
    unsigned int command;
    unsigned char destMac[6];       /* +0x04 */
    unsigned char unk0a[2];
    const void *data;               /* +0x0c */
    unsigned int size;              /* +0x10 */
} WlSetDcfDataMsg;

/* Transmit descriptor handed to the MA-DATA request. */
typedef struct WlTxFrame {
    unsigned short status;          /* +0x00 */
    unsigned short unk02[2];
    unsigned short length;          /* +0x06 */
    unsigned short unk08[3];
    unsigned char rate;             /* +0x0e */
    unsigned char unk0f[9];
    unsigned char destMac[6];       /* +0x18 */
    unsigned char srcMac[6];        /* +0x1e */
    unsigned char unk24[8];
    const void *data;               /* +0x2c */
} WlTxFrame;

extern WlManagerDcf G_023190dc;

extern void FUN_037cb8b4(const void *src, void *dst, unsigned int size);
extern void FUN_037cb774(unsigned short data, void *dst, unsigned int size);
extern WlConfirm *WlReq_MaData(WlRequest *req, WlTxFrame *frame);
extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(unsigned short *reply);

void WMSP_SetDCFData(WlSetDcfDataMsg *msg)
{
    WlDcfConn *conn = G_023190dc.conn;
    WlTxFrame frame;
    unsigned short buf[0x100];
    WlConfirm *cfm;
    unsigned short *reply;

    FUN_037cb8b4(msg->destMac, conn->destMac, 6);
    conn->sendData = msg->data;
    conn->sendSize = (unsigned short)msg->size;
    conn->dcfPending = 1;

    FUN_037cb774(0, &frame, sizeof(frame));
    frame.status = 0;
    frame.length = (unsigned short)msg->size;
    frame.rate = (conn->mode == 2) ? 0x14 : 0xa;
    FUN_037cb8b4(msg->destMac, frame.destMac, 6);
    FUN_037cb8b4(conn->myMac, frame.srcMac, 6);
    frame.data = msg->data;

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
