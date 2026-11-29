// decomp: module=arm7 addr=0x022d352c name=WMSP_SetWEPKeyEx
// flags: -O4,s -noThumb

// API 0x27: like WMSP_SetWEPKey, then also hands the key index to the
// firmware with a 0x207 parameter request. A failed request is reported
// under API 0x14 before the normal 0x27 completion still goes out.

typedef struct Conn {
    unsigned char pad0[0xc4];
    unsigned short keyId;       /* +0xc4 */
    unsigned char padc6[0x196 - 0xc6];
    unsigned short mode;        /* +0x196 */
    int keyed;                  /* +0x198 */
    unsigned char key[0x50];    /* +0x19c */
} Conn;

typedef struct ConnMgr {
    unsigned char pad[0x550];
    Conn *conn;                 /* +0x550 */
} ConnMgr;

typedef struct Req {
    unsigned char pad[4];
    int mode;                   /* +0x4 */
    void *key;                  /* +0x8 */
    int keyId;                  /* +0xc */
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

extern ConnMgr G_023190dc;
extern void func_037cb8b4(void *dst, void *src, int len);
extern void func_037cb820(void *dst, int fill, int len);
extern void *func_037d14bc(void);
extern void func_037d1464(void *ind);
extern WlResult *WlReq_SetParam0207(void *buf, unsigned short arg);

void WMSP_SetWEPKeyEx(Req *req)
{
    unsigned char buf[0x200];
    Conn *conn = G_023190dc.conn;
    unsigned short code;
    Ind *ind;

    conn->mode = (unsigned short)req->mode;
    switch (conn->mode) {
    case 0:
        conn->keyed = 0;
        break;
    case 1:
    case 2:
    case 3:
        conn->keyed = 1;
        break;
    default:
        conn->keyed = 0;
        break;
    }

    if (conn->keyed == 1) {
        func_037cb8b4(req->key, conn->key, 0x50);
    } else {
        func_037cb820(conn->key, 0, 0x50);
    }

    conn->keyId = (unsigned short)req->keyId;
    code = WlReq_SetParam0207(buf, conn->keyId)->code;
    if (code != 0) {
        ind = (Ind *)func_037d14bc();
        ind->apiid = 0x14;
        ind->errcode = 1;
        ind->wlCmdID = 0x207;
        ind->wlResult = code;
        func_037d1464(ind);
    }

    ind = (Ind *)func_037d14bc();
    ind->apiid = 0x27;
    ind->errcode = 0;
    func_037d1464(ind);
}
