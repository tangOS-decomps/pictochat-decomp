// decomp: module=arm7 addr=0x022c2ac4 name=WlIntr_TxStart
// flags: -O4,s -noThumb
typedef struct WlTxState {
    unsigned char pad0[0x30];
    unsigned int f30;            /* +0x30 */
    unsigned char pad1[0x58 - 0x34];
    unsigned int f58;            /* +0x58 */
} WlTxState;

typedef struct WlWork {
    unsigned char pad0[0x42c];
    WlTxState tx;                /* +0x42c */
    unsigned char pad1[0x690 - 0x42c - sizeof(WlTxState)];
    unsigned short f690;         /* +0x690 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define WL_REG(off) (*(volatile unsigned short *)(0x04808000 + (off)))

extern void FUN_00dd48a8(int code);

void WlIntr_TxStart(void)
{
    WlTxState *tx = &WL_WORK->tx;

    WL_REG(0x10) = 0x80;
    if (WL_WORK->f690 & 0x20) {
        unsigned int st = WL_REG(0x214) & 0xff;
        unsigned short count = WL_REG(0x268);
        if (st >= 3 && st <= 5
            && count >= ((tx->f58 >> 1) & 0xfff)
            && count <= ((tx->f30 >> 1) & 0xfff)) {
            WL_REG(0x244) |= 0x80;
            WL_REG(0x244) &= ~0x80;
        }
    }

    if (WL_REG(0) != 0x1440 && (WL_REG(0x19c) & 0x42) == 0x42) {
        unsigned short v = WL_REG(0x2b8);
        if (v != 0) {
            unsigned int i = 0;
            while (v == WL_REG(0x2b8)) {
                if (i++ > 1000) {
                    FUN_00dd48a8(0x40);
                    break;
                }
            }
        }
    }
}
