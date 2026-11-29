// decomp: module=arm7 addr=0x022d0798 name=WlReq_SetBeaconPeriod
// flags: -noThumb

// FUN_022cfda4 command builder with opcode 0x242 and a single argument.

extern void WlReq_Send(void *blk);

unsigned short *WlReq_SetBeaconPeriod(unsigned short *p, unsigned short a)
{
    unsigned short *q;

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0x242;
    p[7] = 1;
    p[8] = a;

    q = p + p[7];
    q[8] = p[6];
    q[9] = 1;

    WlReq_Send(p);
    return q + 8;
}
