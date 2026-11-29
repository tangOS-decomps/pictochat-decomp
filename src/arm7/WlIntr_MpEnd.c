// decomp: module=arm7 addr=0x022c29d4 name=WlIntr_MpEnd
// flags: -O4,s -noThumb
typedef struct WlTxFrame {
    unsigned short f0;
    unsigned short destBits;     /* +0x02 */
    unsigned char pad0[0xa - 4];
    unsigned short fa;           /* +0x0a */
    unsigned char pad1[0x24 - 0xc];
    unsigned short f24;          /* +0x24 */
} WlTxFrame;

typedef struct WlTxState {
    unsigned char pad0[0x3c];
    unsigned short enabled;      /* +0x3c */
    unsigned char pad1[0x44 - 0x3e];
    WlTxFrame *frame;            /* +0x44 */
} WlTxState;

typedef struct WlWork {
    unsigned char pad0[0x400];
    unsigned short f400;         /* +0x400 */
    unsigned char pad1[0x42c - 0x402];
    WlTxState tx;                /* +0x42c */
    unsigned char pad3[0x690 - 0x474];
    unsigned short f690;         /* +0x690 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void FUN_00dd43a0(unsigned short len, void *buf);
extern void WlTask_Add(int prio, int id);
extern unsigned char G_037fa998[];

void WlIntr_MpEnd(int arg)
{
    WlTxState *tx = &WL_WORK->tx;

    *(volatile unsigned short *)0x04808010 = 0x1000;
    if (tx->enabled == 0)
        return;

    if ((WL_WORK->f690 & 0x10) && arg != 0) {
        unsigned short b6 = *(volatile unsigned short *)0x048080b6;
        unsigned short st = *(volatile unsigned short *)0x04808214;
        if ((st == 3 || st == 5) && b6 == 0) {
            unsigned int n = 0;
            WlTxFrame *f = tx->frame;
            unsigned short bits = f->destBits;
            while (bits != 0) {
                n += bits & 1;
                bits >>= 1;
            }
            FUN_00dd43a0((unsigned short)(n * (f->f24 + 10) + 0xc0 + f->fa * 4), G_037fa998);
            WL_WORK->f400++;
            return;
        }
    }
    WlTask_Add(0, 0x10);
}
