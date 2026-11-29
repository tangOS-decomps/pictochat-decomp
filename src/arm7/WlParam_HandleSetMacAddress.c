// decomp: module=arm7 addr=0x022dc1e0 name=WlParam_HandleSetMacAddress
// flags: -noThumb

// Stamps 1 into the caller's status halfword and reports success. Only when
// the ARM7 state block's mode word at +0x34c reads 0x10 is the real handler
// WlParam_SetMacAddress run on the payload at +0x10, and its result becomes the answer.

extern int WlParam_SetMacAddress(void *);

int WlParam_HandleSetMacAddress(char *pkt, unsigned short *status)
{
    int r = 1;
    status[1] = 1;
    if (*(unsigned short *)((char *)*(int *)0x0380fff4 + 0x34c) == 0x10) {
        r = WlParam_SetMacAddress(pkt + 0x10);
    }
    return r;
}
