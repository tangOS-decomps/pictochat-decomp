// decomp: module=arm7 addr=0x022dc328 name=WlParam_HandleSetBeaconType
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword; the
// beacon type is only changed while no more than 0x20 buffers are counted at
// +0x34c (otherwise the answer is 1).

typedef struct Req {
    char pad0[0x10];
    unsigned short value;           /* +0x10 */
} Req;

extern int WlParam_SetBeaconType(unsigned int v);

int WlParam_HandleSetBeaconType(Req *req, unsigned short *status)
{
    int r = 1;

    status[1] = 1;
    if (*(unsigned short *)(*(unsigned char **)0x0380fff4 + 0x34c) <= 0x20) {
        r = WlParam_SetBeaconType(req->value);
    }
    return r;
}
