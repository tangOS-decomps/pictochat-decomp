// decomp: module=arm7 addr=0x022d0a2c name=WMSP_Initialize
// flags: -O4,s -noThumb

typedef struct WlShared {
    unsigned short *state;      /* +0x00 */
    unsigned int unk04;
    void *unk08;                /* +0x08 */
} WlShared;

typedef struct WlInitMsg {
    unsigned int command;       /* +0x00 */
    WlShared *shared;           /* +0x04 */
    void *conn;                 /* +0x08 */
    void *unk0c;                /* +0x0c */
    void *unk10;                /* +0x10 */
} WlInitMsg;

typedef struct WlManagerInit {
    unsigned char unk000[0x54c];
    WlShared *shared;           /* +0x54c */
    void *conn;                 /* +0x550 */
} WlManagerInit;

extern WlManagerInit G_023190dc;

extern void WMSP_InitStatus(void *arg);
extern int WMSP_InitWlDevice(unsigned short *code, unsigned short *status);
extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(unsigned short *reply);

void WMSP_Initialize(WlInitMsg *msg)
{
    WlShared *shared = msg->shared;
    unsigned short status;
    unsigned short code;
    unsigned short *reply;

    void *conn;

    G_023190dc.shared = shared;
    conn = msg->conn;
    G_023190dc.conn = conn;
    shared->state = conn;
    shared->unk08 = msg->unk0c;
    WMSP_InitStatus(msg->unk10);

    if (WMSP_InitWlDevice(&status, &code) == 0) {
        reply = FUN_037d14bc();
        reply[0] = 0;
        reply[1] = 1;
        reply[2] = status;
        reply[3] = code;
        FUN_037d1464(reply);
    } else {
        *shared->state = 2;
        reply = FUN_037d14bc();
        reply[0] = 0;
        reply[1] = 0;
        FUN_037d1464(reply);
    }
}
