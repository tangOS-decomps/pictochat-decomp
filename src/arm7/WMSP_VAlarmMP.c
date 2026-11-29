// decomp: module=arm7 addr=0x022d4188 name=WMSP_VAlarmMP
// flags: -O4,s -noThumb
//
// API 0x1c, queued once a frame by WMSP_PostVAlarmMP. Clears the busy flag,
// feeds the frame's link level into the RSSI average every +0xc0 frames, then
// tops up the parent's MP credit (capped at 0x100) and starts an exchange when
// one is due; a child instead kicks its queued send if the queue is idle.

typedef struct Status {
    unsigned short state;           /* +0x000 */
    unsigned char pad002[0x60 - 0x2];
    unsigned short childSendReq;    /* +0x060 */
    short mpCount;                  /* +0x062 */
    short mpLimitCount;             /* +0x064 */
    unsigned char pad066[0x88 - 0x66];
    unsigned short vblankFlag;      /* +0x088 */
    unsigned char pad08a[0x9e - 0x8a];
    unsigned short keepAlive;       /* +0x09e */
    unsigned short keepAliveTimer;  /* +0x0a0 */
    unsigned char pad0a2[0xbc - 0xa2];
    unsigned short linkLevel;       /* +0x0bc */
    unsigned short rssiSample;      /* +0x0be */
    unsigned short rssiTimer;       /* +0x0c0 */
    unsigned char pad0c2[0xce - 0xc2];
    unsigned short valarmBusy;      /* +0x0ce */
    unsigned char pad0d0[0x182 - 0xd0];
    unsigned short mpActive;        /* +0x182 */
    unsigned char pad184[0x734 - 0x184];
    int sendQueueInUse;             /* +0x734 */
    unsigned char pad738[0x7c2 - 0x738];
    short mpCurrentFreq;            /* +0x7c2 */
    unsigned short mpCurrentMaxFreq; /* +0x7c4 */
    unsigned short keepAliveMode;   /* +0x7c6 */
} Status;

typedef struct StatusRef {
    unsigned char pad[0x550];
    Status *status;                 /* +0x550 */
} StatusRef;

extern StatusRef G_023190dc;
extern int func_037cb520(void);
extern void func_037cb534(int state);
extern void WlRssi_Push(unsigned char rssi);
extern unsigned short WlRssi_GetAverage(void);
extern void FUN_022d4968(unsigned short mask);
extern void FUN_022d4470(void);

void WMSP_VAlarmMP(void *req)
{
    Status *status = G_023190dc.status;
    int enabled;
    int start;

    status->valarmBusy = 0;
    status->vblankFlag = 1;

    status->rssiTimer--;
    if (status->rssiTimer == 0) {
        if (status->rssiSample == 0xffff) {
            status->rssiSample = 4;
        }
        WlRssi_Push((unsigned char)status->rssiSample);
        status->linkLevel = WlRssi_GetAverage();
        status->rssiSample = 0xffff;
        status->rssiTimer = 1;
    }

    if (status->state == 9) {
        int idle;

        enabled = func_037cb520();
        if (status->mpActive == 0) {
            status->mpCount = 0;
            func_037cb534(enabled);
            return;
        }

        idle = 1;
        if (status->mpCount > 0 && status->mpLimitCount > 0) {
            idle = 0;
        }
        if (status->mpCount < 0) {
            status->mpCount = 0;
        }
        status->mpCount += status->mpCurrentFreq;
        if (status->mpCount > 0x100) {
            status->mpCount = 0x100;
        }
        status->mpLimitCount = status->mpCurrentMaxFreq;

        if (idle && status->mpCount > 0 && status->mpLimitCount > 0) {
            start = 1;
        } else {
            start = 0;
        }
        func_037cb534(enabled);

        if (start) {
            FUN_022d4968(0xffff);
        }

        if (status->keepAliveMode == 1) {
            status->keepAliveTimer--;
            if (status->keepAliveTimer == 0) {
                status->keepAlive = 1;
                status->keepAliveTimer = 60;
            }
        }
    } else if (status->state == 10) {
        start = 0;
        enabled = func_037cb520();
        if (status->sendQueueInUse != 1) {
            status->childSendReq = 0;
            start = 1;
        }
        func_037cb534(enabled);

        if (start == 1) {
            FUN_022d4470();
        }
    }
}
