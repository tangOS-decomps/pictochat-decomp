// decomp: module=arm7 addr=0x022d3244 name=WMSP_StartDCF
// flags: -O4,s -noThumb

typedef struct WlDcfConn {
    unsigned short state;           /* +0x00 */
    unsigned char unk02[0x0e];
    unsigned int dcfActive;         /* +0x10 */
    unsigned char unk14[4];
    unsigned int unk18;             /* +0x18 */
    unsigned char unk1c[0x8c];
    unsigned int recvCount;         /* +0xa8 */
    unsigned short unkac;           /* +0xac */
    unsigned short unkae;           /* +0xae */
    unsigned char *recvBuf;         /* +0xb0 */
    unsigned char *recvBufEnd;      /* +0xb4 */
    unsigned short recvBufSize;     /* +0xb8 */
} WlDcfConn;

typedef struct WlManagerDcf {
    unsigned char unk000[0x550];
    WlDcfConn *conn;                /* +0x550 */
} WlManagerDcf;

typedef struct WlStartDcfMsg {
    unsigned int command;
    unsigned char *recvBuf;         /* +0x04 */
    unsigned int recvBufSize;       /* +0x08 */
} WlStartDcfMsg;

extern WlManagerDcf G_023190dc;

extern int FUN_037cb520(void);
extern void FUN_037cb534(int enabled);
extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(unsigned short *reply);

void WMSP_StartDCF(WlStartDcfMsg *msg)
{
    WlDcfConn *conn = G_023190dc.conn;
    unsigned char *buf = msg->recvBuf;
    unsigned short size = (unsigned short)msg->recvBufSize;
    int enabled = FUN_037cb520();
    unsigned short *reply;

    conn->recvBuf = buf;
    conn->recvBufSize = size;
    conn->recvBufEnd = buf + size;
    conn->unkae = 0;
    conn->recvCount = 0;
    conn->unkac = 0;
    conn->unk18 = 0;
    conn->state = 0xb;

    reply = FUN_037d14bc();
    reply[0] = 0x11;
    reply[1] = 0;
    reply[2] = 0xe;
    FUN_037d1464(reply);

    conn->dcfActive = 1;
    FUN_037cb534(enabled);
}
