// decomp: module=arm7 addr=0x022d3718 name=WMSP_SetBeaconTxRxInd
// flags: -O4,s -noThumb

// API 0x19: turns the beacon send/receive indications on or off with
// firmware request 0x215 and replies with the result.

typedef struct Req {
    unsigned short apiid;
    unsigned short pad;
    unsigned int enable;        /* +0x4 */
} Req;

typedef struct WlResult {
    unsigned short pad[2];
    unsigned short code;        /* +0x4 */
} WlResult;

typedef struct Ind {
    unsigned short apiid;
    unsigned short errcode;
    unsigned short wlCmdID;
    unsigned short wlResult;
} Ind;

extern WlResult *WlReq_SetParam0215(void *buf, unsigned short enable);
extern void *func_037d14bc(void);
extern void func_037d1464(void *ind);

void WMSP_SetBeaconTxRxInd(Req *req)
{
    unsigned char buf[0x200];
    unsigned short code = WlReq_SetParam0215(buf, (unsigned short)req->enable)->code;
    Ind *ind;

    if (code != 0) {
        ind = (Ind *)func_037d14bc();
        ind->apiid = 0x19;
        ind->errcode = 1;
        ind->wlCmdID = 0x215;
        ind->wlResult = code;
        func_037d1464(ind);
    } else {
        ind = (Ind *)func_037d14bc();
        ind->apiid = 0x19;
        ind->errcode = 0;
        func_037d1464(ind);
    }
}
