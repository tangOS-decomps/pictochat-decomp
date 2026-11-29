// decomp: module=arm7 addr=0x022dc3fc name=WlParam_HandleSetCcaModeEdTh
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword, sets
// the CCA mode and energy-detect threshold, and on success also writes the
// third value (0..0x3f, else error 5) to baseband register 0x2e.

typedef struct Req {
    char pad0[0x10];
    unsigned short ccaMode;         /* +0x10 */
    unsigned short edThreshold;     /* +0x12 */
    unsigned short bb2e;            /* +0x14 */
} Req;

extern int WlParam_SetCcaModeEdTh(unsigned int mode, unsigned int value);
extern unsigned int WlHw_WriteBb(unsigned short reg, unsigned short data);

int WlParam_HandleSetCcaModeEdTh(Req *req, unsigned short *status)
{
    int r;

    status[1] = 1;
    if (req->bb2e > 0x3f) {
        return 5;
    }
    r = WlParam_SetCcaModeEdTh(req->ccaMode, req->edThreshold);
    if (r == 0) {
        WlHw_WriteBb(0x2e, req->bb2e);
    }
    return r;
}
