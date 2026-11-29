// decomp: module=arm7 addr=0x022d6d80 name=WlWork_ClearBufLists
// flags: -noThumb
// Resets the eight 12-byte queue headers that start at +0x194 in the ARM7
// state block.
extern void BufList_Clear(void *);

void WlWork_ClearBufLists(void)
{
    unsigned char *p = *(unsigned char **)0x0380fff4;
    BufList_Clear(p + 0x194);
    BufList_Clear(p + 0x1a0);
    BufList_Clear(p + 0x1ac);
    BufList_Clear(p + 0x1b8);
    BufList_Clear(p + 0x1c4);
    BufList_Clear(p + 0x1d0);
    BufList_Clear(p + 0x1dc);
    BufList_Clear(p + 0x1e8);
}
