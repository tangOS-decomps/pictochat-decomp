// decomp: module=arm7 addr=0x022d435c name=WMSP_KickNextMP_Child
// flags: -O4,s -noThumb
//
// Request handler: a child sends its queued key data (WMSP_SendMaKeyData, still FUN_022d4470).

typedef struct Status {
    unsigned short state;       /* +0x0 */
} Status;

typedef struct StatusRef {
    unsigned char pad[0x550];
    Status *status;             /* +0x550 */
} StatusRef;

typedef struct Req {
    unsigned short apiid;
    unsigned short pad;
    unsigned int pollBitmap;    /* +0x4 */
} Req;

extern StatusRef G_023190dc;
extern void FUN_022d4470(void);

void WMSP_KickNextMP_Child(Req *req)
{
    if (G_023190dc.status->state == 10) {
        FUN_022d4470();
    }
}
