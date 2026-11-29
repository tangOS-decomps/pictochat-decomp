// decomp: module=arm7 addr=0x022dc278 name=WlParam_HandleSetMacMode
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword and
// changes the MAC mode through WlHw_SetMacMode, but answers 1 instead while
// more than 0x20 buffers are counted at +0x34c, or exactly 0x20 with the
// flag at +0x356 set.

typedef struct Req {
    char pad0[0x10];
    unsigned short value;           /* +0x10 */
} Req;

typedef struct Base {
    char pad000[0x34c];
    unsigned short bufAvail;        /* +0x34c */
    char pad34e[0x356 - 0x34e];
    unsigned short f356;            /* +0x356 */
} Base;

extern int WlHw_SetMacMode(unsigned int v);

int WlParam_HandleSetMacMode(Req *req, unsigned short *status)
{
    Base *g;

    status[1] = 1;
    g = *(Base **)0x0380fff4;
    if (g->bufAvail > 0x20) {
        return 1;
    }
    if (g->bufAvail == 0x20 && g->f356 != 0) {
        return 1;
    }
    return WlHw_SetMacMode(req->value);
}
