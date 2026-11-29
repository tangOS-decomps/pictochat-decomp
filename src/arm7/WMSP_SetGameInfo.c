// decomp: module=arm7 addr=0x022d3624 name=WMSP_SetGameInfo
// flags: -O4,s -noThumb

// API 0x18: copies the new game info and the attribute flags into the parent
// parameters, rebuilds the beacon's game info element and hands it to the
// firmware (request 0x245). The reply carries the firmware result on failure.

typedef struct ParentParam {
    void *userGameInfo;             /* +0xe8 */
    unsigned short userGameInfoLength; /* +0xec */
    unsigned short pad;
    unsigned int ggid;              /* +0xf0 */
    unsigned short tgid;            /* +0xf4 */
    unsigned short entryFlag;       /* +0xf6 */
    unsigned short maxEntry;        /* +0xf8 */
    unsigned short multiBootFlag;   /* +0xfa */
    unsigned short KS_Flag;         /* +0xfc */
    unsigned short CS_Flag;         /* +0xfe */
} ParentParam;

typedef struct Status {
    unsigned char pad[0xe8];
    ParentParam pparam;             /* +0xe8 */
} Status;

typedef struct StatusRef {
    unsigned char pad[0x550];
    Status *status;                 /* +0x550 */
} StatusRef;

typedef struct Req {
    unsigned short apiid;
    unsigned short pad;
    void *userGameInfo;             /* +0x4 */
    unsigned int userGameInfoLength; /* +0x8 */
    unsigned int ggid;              /* +0xc */
    unsigned int tgid;              /* +0x10 */
    unsigned int attribute;         /* +0x14 */
} Req;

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
extern void WlBeacon_SetGameInfo(void *dst, void *src);
extern WlResult *WlReq_SetGameInfo(void *dst, unsigned short len, void *src);
extern void *func_037d14bc(void);
extern void func_037d1464(void *ind);

void WMSP_SetGameInfo(Req *req)
{
    unsigned char buf[0x200];
    unsigned char elem[0x80];
    Status *status = G_023190dc.status;
    WlResult *res;
    Ind *ind;
    unsigned char attr;

    status->pparam.userGameInfo = req->userGameInfo;
    status->pparam.userGameInfoLength = (unsigned short)req->userGameInfoLength;
    status->pparam.ggid = req->ggid;
    status->pparam.tgid = (unsigned short)req->tgid;
    attr = (unsigned char)req->attribute;
    status->pparam.entryFlag = (attr & 1) ? 1 : 0;
    status->pparam.multiBootFlag = (attr & 2) ? 1 : 0;
    status->pparam.KS_Flag = (attr & 4) ? 1 : 0;
    status->pparam.CS_Flag = (attr & 8) ? 1 : 0;

    WlBeacon_SetGameInfo(elem, &status->pparam);
    res = WlReq_SetGameInfo(buf, (unsigned short)(status->pparam.userGameInfoLength + 0x10), elem);

    ind = (Ind *)func_037d14bc();
    ind->apiid = 0x18;
    if (res->code == 0) {
        ind->errcode = 0;
    } else {
        ind->errcode = 1;
    }
    if (res->code != 0) {
        ind->wlCmdID = 0x245;
        ind->wlResult = res->code;
    }
    func_037d1464(ind);
}
