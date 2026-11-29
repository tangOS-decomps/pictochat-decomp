// decomp: module=arm7 addr=0x022d6ca8 name=WlWork_InitBufLists
// flags: -noThumb

extern void *G_0380fff4;
extern void BufList_Init(void *dst, int n);
extern int FUN_037c58fc(void *dst, int n);

void WlWork_InitBufLists(int *a0)
{
    char *heap = (char *)G_0380fff4;
    char *chan;

    *(int *)(heap + 0x17c) = a0[0];
    chan = heap + 0x344;
    *(int *)(heap + 0x180) = a0[1];
    *(int *)(heap + 0x184) = a0[2];

    BufList_Init(heap + 0x188, 2);
    BufList_Init(heap + 0x194, 3);
    BufList_Init(heap + 0x1a0, 4);
    BufList_Init(heap + 0x1ac, 5);
    BufList_Init(heap + 0x1b8, 6);
    BufList_Init(heap + 0x1c4, 7);
    BufList_Init(heap + 0x1d0, 8);
    BufList_Init(heap + 0x1dc, 9);
    BufList_Init(heap + 0x1e8, 0xa);
    BufList_Init(heap + 0x1f4, 0xb);
    BufList_Init(heap + 0x200, 0xc);

    {
        int r = FUN_037c58fc(heap + 0x188, 0x81);

        *(int *)(chan + 0x9c) = r + 0xc;
        *(unsigned short *)(chan + 0xa0) = 0;
        *(unsigned short *)(chan + 0xa4) = 0;
    }
}
