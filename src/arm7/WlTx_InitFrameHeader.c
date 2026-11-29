// decomp: module=arm7 addr=0x022dffc4 name=WlTx_InitFrameHeader
// flags: -O4,s -noThumb
//
// Zeroes the 0x2c-byte record at `p`, stamps its +0x10 halfword with the
// timing value from WlParam_GetRateCost, then arms the sub-object at +0x18 with
// WlMem_CopyMacTriple, handing it the caller's argument plus two fields of the
// object behind the global at 0x0380fff4 (+0x324 and +0x3a8).

extern void func_037cb774(int value, void *dst, int size);
extern int WlParam_GetRateCost(void);
extern void WlMem_CopyMacTriple(void *dst, void *arg, void *a, void *b);

extern char *G_0380fff4;

void WlTx_InitFrameHeader(void *p, void *arg)
{
    char *base;

    func_037cb774(0, p, 0x2c);
    *(unsigned short *)((char *)p + 0x10) = WlParam_GetRateCost();

    base = G_0380fff4;
    WlMem_CopyMacTriple((char *)p + 0x18, arg, base + 0x324, base + 0x3a8);
}
