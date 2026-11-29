// decomp: module=arm7 addr=0x022d4384 name=WMSP_KickNextMP_Resume
// flags: -O4,s -noThumb
//
// Request handler: a parent re-sends the MP frame to the children in the request's poll bitmap.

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
extern void WMSP_ResumeMaMP(int pollBitmap);

void WMSP_KickNextMP_Resume(Req *req)
{
    if (G_023190dc.status->state == 9) {
        WMSP_ResumeMaMP((unsigned short)req->pollBitmap);
    }
}
