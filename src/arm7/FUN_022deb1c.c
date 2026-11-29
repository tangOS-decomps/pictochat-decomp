// decomp: module=arm7 addr=0x022deb1c name=FUN_022deb1c
// flags: -O4,s -noThumb
//
// Under the IRQ lock: unless work flag bit 7 is set, calls WlHw_StopUnlessBusy(0);
// then writes 0xc0 to W register 0xb4 and clears two counters in the TX state.

typedef struct WlTxState {
    unsigned char pad0[0x50];
    unsigned short unk_50;          /* +0x50 */
    unsigned char pad1[0x12];
    unsigned short unk_64;          /* +0x64 */
} WlTxState;

typedef struct WlWork {
    unsigned char pad0[0x33a];
    unsigned short b0 : 1;          /* +0x33a */
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
    unsigned short b4 : 1;
    unsigned short b5 : 1;
    unsigned short b6 : 1;
    unsigned short b7 : 1;
    unsigned char pad1[0xf0];
    WlTxState tx;                   /* +0x42c */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define REG_W_TXREQ_RESET (*(volatile unsigned short *)0x048080b4)

extern int FUN_037c9084(int mask);
extern void FUN_037c904c(int saved);
extern void WlHw_StopUnlessBusy(int value);

void FUN_022deb1c(void)
{
    WlTxState *tx = &WL_WORK->tx;
    int saved = FUN_037c9084(0x1000000);

    if (!WL_WORK->b7) {
        WlHw_StopUnlessBusy(0);
    }
    REG_W_TXREQ_RESET = 0xc0;
    tx->unk_50 = 0;
    tx->unk_64 = 0;
    FUN_037c904c(saved);
}
