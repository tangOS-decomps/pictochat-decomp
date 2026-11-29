// decomp: module=arm7 addr=0x022d4328 name=WMSP_KickNextMP_Parent
// flags: -O4,s -noThumb
//
// Request handler: a parent sends the next MP frame to the children in the request's poll bitmap (WMSP_SendMaMP, still FUN_022d4968).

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
extern void FUN_022d4968(unsigned short pollBitmap);

void WMSP_KickNextMP_Parent(Req *req)
{
    if (G_023190dc.status->state == 9) {
        FUN_022d4968((unsigned short)req->pollBitmap);
    }
}
