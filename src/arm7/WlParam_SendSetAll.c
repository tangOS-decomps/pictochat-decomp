// decomp: module=arm7 addr=0x022ce3e8 name=WlParam_SendSetAll
// flags: -O4,s -noThumb

typedef unsigned short u16;
typedef unsigned int u32;

/* Connection state the wireless manager keeps for the current parent. */
typedef struct WlConn {
    unsigned char unk000[0xc4];
    u16 unk0c4;                 /* +0x0c4 */
    unsigned char unk0c6[0x1a];
    unsigned char bssid[6];     /* +0x0e0 */
    u16 mode;                   /* +0x0e6 */
    unsigned char unk0e8[0xae];
    u16 unk196;                 /* +0x196 */
    u32 ssidValid;              /* +0x198 */
    unsigned char ssid[0x50];   /* +0x19c */
    u16 unk1ec;                 /* +0x1ec */
    u16 unk1ee;                 /* +0x1ee */
    unsigned char unk1f0[4];
    u16 unk1f4;                 /* +0x1f4 */
} WlConn;

typedef struct WlManager {
    unsigned char unk000[0x550];
    WlConn *conn;               /* +0x550 */
} WlManager;

/* MLME request block this routine fills in. */
typedef struct WlJoinReq {
    unsigned char unk00[0x10];
    unsigned char bssid[6];     /* +0x10 */
    u16 kind;                   /* +0x16 */
    u16 unk18;                  /* +0x18 */
    u16 unk1a;
    u16 mode;                   /* +0x1c */
    u16 unk1e;                  /* +0x1e */
    u16 unk20;                  /* +0x20 */
    u16 unk22;                  /* +0x22 */
    unsigned char ssid[0x50];   /* +0x24 */
    u16 unk74;                  /* +0x74 */
    u16 unk76;                  /* +0x76 */
    u16 unk78;                  /* +0x78 */
    u16 unk7a;                  /* +0x7a */
    unsigned char unk7c[8];     /* +0x7c */
    unsigned char unk84[0x18];  /* +0x84 */
    u16 unk9c;                  /* +0x9c */
    u16 ssidValid;              /* +0x9e */
} WlJoinReq;

typedef struct WlReply {
    u16 command;
    u16 length;
    u16 code;
    u16 status;
} WlReply;

extern WlManager G_023190dc;

extern void FUN_037cb8b4(const void *src, void *dst, unsigned int size);
extern void FUN_037cb774(u16 data, void *dst, unsigned int size);
extern u16 *WlReq_ParamSetAll(WlJoinReq *req);
extern WlReply *FUN_037d14bc(void);
extern void FUN_037d1464(WlReply *reply);

int WlParam_SendSetAll(int command, WlJoinReq *req)
{
    WlConn *conn = G_023190dc.conn;
    u16 *result;
    u16 status;
    WlReply *reply;

    FUN_037cb8b4(conn->bssid, req->bssid, 6);
    req->kind = 7;
    req->unk18 = conn->unk1f4;
    req->unk1e = conn->unk1ec;
    req->mode = conn->mode;
    if (conn->ssidValid == 0) {
        req->unk20 = 0;
        req->unk22 = 0;
        FUN_037cb774(0, req->ssid, 0x50);
        req->ssidValid = 0;
    } else {
        req->unk20 = conn->unk196;
        req->unk22 = conn->unk0c4;
        FUN_037cb8b4(conn->ssid, req->ssid, 0x50);
        req->ssidValid = 1;
    }
    req->unk74 = 1;
    req->unk76 = 1;
    req->unk78 = (conn->mode == 1) ? 0 : 0x10;
    req->unk7a = 0xa;
    if (command == 0x26) {
        FUN_037cb774(0, req->unk7c, 0x20);
    } else {
        FUN_037cb774(0, req->unk7c, 8);
        FUN_037cb774(0xffff, req->unk84, 0x18);
    }
    req->unk9c = conn->unk1ee;

    result = WlReq_ParamSetAll(req);
    status = result[2];
    if (status == 0) {
        return 1;
    }
    reply = FUN_037d14bc();
    reply->command = (u16)command;
    reply->length = 1;
    reply->code = 0x200;
    reply->status = status;
    FUN_037d1464(reply);
    return 0;
}
