// decomp: module=arm7 addr=0x022d37d4 name=WMSP_SetLifeTime
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef unsigned long long OSTick;

typedef struct WlLifeConn {
    unsigned char unk000[0x738];
    OSTick lastRecvTick[16];        /* +0x738 */
    OSTick mpLifeTime;              /* +0x7b8 */
} WlLifeConn;

typedef struct WlManagerLife {
    unsigned char unk000[0x550];
    WlLifeConn *conn;               /* +0x550 */
} WlManagerLife;

typedef struct WlSetLifeTimeMsg {
    unsigned int command;
    unsigned int tableNumber;       /* +0x04 */
    unsigned int camLifeTime;       /* +0x08 */
    unsigned int frameLifeTime;     /* +0x0c */
    unsigned int mpLifeTime;        /* +0x10 */
} WlSetLifeTimeMsg;

/* The DS system clock over the /64 prescaler is 0x82ea/64 ticks per millisecond. */
#define TICKS_PER_MSEC_NUM 0x82ea

extern WlManagerLife G_023190dc;

extern WlConfirm *WlReq_SetLifeTime(WlRequest *req, unsigned short a, unsigned short b,
                                     unsigned short c);
extern OSTick FUN_037caa3c(void);
extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(unsigned short *reply);

void WMSP_SetLifeTime(WlSetLifeTimeMsg *msg)
{
    unsigned short buf[0x100];
    unsigned short tableNumber = (unsigned short)msg->tableNumber;
    unsigned short camLifeTime = (unsigned short)msg->camLifeTime;
    unsigned short frameLifeTime = (unsigned short)msg->frameLifeTime;
    unsigned short mpLifeTime = (unsigned short)msg->mpLifeTime;
    WlLifeConn *conn = G_023190dc.conn;
    unsigned short result;
    unsigned short *reply;
    OSTick now;
    int i;

    result = WlReq_SetLifeTime((WlRequest *)buf, tableNumber, camLifeTime, frameLifeTime)->resultCode;
    if (result != 0) {
        reply = FUN_037d14bc();
        reply[0] = 0x1d;
        reply[1] = 1;
        reply[2] = 0x211;
        reply[3] = result;
        FUN_037d1464(reply);
        return;
    }

    if (mpLifeTime != 0xffff) {
        conn->mpLifeTime = (mpLifeTime == 0) ? 1 : ((OSTick)(mpLifeTime * 100) * TICKS_PER_MSEC_NUM) / 64;
    } else {
        conn->mpLifeTime = 0;
    }

    now = FUN_037caa3c() | 1;
    for (i = 0; i < 16; i++) {
        conn->lastRecvTick[i] = now;
    }

    reply = FUN_037d14bc();
    reply[0] = 0x1d;
    reply[1] = 0;
    FUN_037d1464(reply);
}
