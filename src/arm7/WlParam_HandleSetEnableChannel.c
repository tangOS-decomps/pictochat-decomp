// decomp: module=arm7 addr=0x022dc238 name=WlParam_HandleSetEnableChannel
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword; the
// enabled-channel mask is only changed while the buffer count at +0x34c is
// 0x10 (otherwise the answer is 1).

typedef struct Req {
    char pad0[0x10];
    unsigned short value;           /* +0x10 */
} Req;

extern int WlParam_SetEnableChannel(unsigned int v);

int WlParam_HandleSetEnableChannel(Req *req, unsigned short *status)
{
    int r = 1;

    status[1] = 1;
    if (*(unsigned short *)(*(unsigned char **)0x0380fff4 + 0x34c) == 0x10) {
        r = WlParam_SetEnableChannel(req->value);
    }
    return r;
}
