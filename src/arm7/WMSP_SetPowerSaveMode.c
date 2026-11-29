// decomp: module=arm7 addr=0x022d6808 name=WMSP_SetPowerSaveMode
// flags: -O4,s -noThumb
//
// API 0x28, DCF child only: switches the firmware's power-management mode
// (request 1) and then sends an empty data frame to the parent so it learns
// the new state; that frame's failure is reported under command 0x100.

typedef struct Status {
    unsigned short state;           /* +0x000 */
    unsigned char pad002[0x18 - 0x2];
    int psFrameBusy;                /* +0x018 */
    unsigned char pad01c[0xa2 - 0x1c];
    unsigned char psDestAdrs[6];    /* +0x0a2 */
    void *psFrame;                  /* +0x0a8 */
    unsigned short psFrameLen;      /* +0x0ac */
    unsigned char pad0ae[0xe0 - 0xae];
    unsigned char macAdrs[6];       /* +0x0e0 */
    unsigned char pad0e6[0x18a - 0xe6];
    unsigned char bssid[6];         /* +0x18a */
    unsigned char pad190[0x1ec - 0x190];
    unsigned short rate;            /* +0x1ec */
} Status;

typedef struct StatusRef {
    unsigned char pad[0x550];
    Status *status;                 /* +0x550 */
} StatusRef;

typedef struct Req {
    unsigned short apiid;
    unsigned short pad;
    int psEnable;                   /* +0x4 */
} Req;

typedef struct TxFrame {
    unsigned short frameId;         /* +0x00 */
    unsigned char pad02[4];
    unsigned short length;          /* +0x06 */
    unsigned char pad08[6];
    unsigned char rate;             /* +0x0e */
    unsigned char pad0f[0x18 - 0xf];
    unsigned char destAdrs[6];      /* +0x18 */
    unsigned char srcAdrs[6];       /* +0x1e */
    unsigned char pad24[0x2c - 0x24];
    void *datap;                    /* +0x2c */
} TxFrame;

typedef struct WlResult {
    unsigned short pad[2];
    unsigned short code;            /* +0x4 */
} WlResult;

typedef struct Ind {
    unsigned short apiid;
    unsigned short errcode;
    unsigned short wlCmdID;
    unsigned short wlResult;
} Ind;

extern StatusRef G_023190dc;
extern void *func_037d14bc(void);
extern void func_037d1464(void *ind);
extern void func_037cb8b4(const void *src, void *dst, int len);
extern void FUN_037cb774(unsigned short data, void *dest, unsigned int size);
extern WlResult *WlReq_MlmePowerMgt(void *buf, unsigned short pwrMgtMode, unsigned short wakeUp, unsigned short receiveDtims);
extern WlResult *WlReq_MaData(void *buf, TxFrame *frame);

void WMSP_SetPowerSaveMode(Req *req)
{
    unsigned char buf[0x200];
    TxFrame frame;
    unsigned char *wlBuf = buf;
    Status *status = G_023190dc.status;
    Ind *ind;
    WlResult *res;
    Status *st;

    ind = (Ind *)func_037d14bc();
    ind->apiid = 0x28;
    if (status->state != 0xb) {
        ind->errcode = 3;
        func_037d1464(ind);
        return;
    }

    res = WlReq_MlmePowerMgt(wlBuf, (unsigned short)(req->psEnable == 1 ? 1 : 0), 0, 1);
    if (res->code != 0) {
        ind->errcode = 1;
        ind->wlCmdID = 1;
        ind->wlResult = res->code;
        func_037d1464(ind);
        return;
    }

    st = G_023190dc.status;
    func_037cb8b4(st->bssid, st->psDestAdrs, 6);
    st->psFrame = buf;
    st->psFrameLen = 0;
    st->psFrameBusy = 1;

    FUN_037cb774(0, &frame, sizeof(frame));
    frame.frameId = 0;
    frame.length = 0;
    frame.rate = (st->rate == 2) ? 0x14 : 0xa;
    func_037cb8b4(st->bssid, frame.destAdrs, 6);
    func_037cb8b4(st->macAdrs, frame.srcAdrs, 6);
    frame.datap = buf;

    res = WlReq_MaData(buf, &frame);
    if (res->code != 0) {
        ind->errcode = 1;
        ind->wlCmdID = 0x100;
        ind->wlResult = res->code;
        func_037d1464(ind);
    } else {
        ind->errcode = 0;
        func_037d1464(ind);
    }
}
