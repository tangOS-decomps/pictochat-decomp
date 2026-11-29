// decomp: module=arm7 addr=0x022c2ac4 name=WlIntr_TxStart
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

#define WL_REG(off) (*(volatile unsigned short *)(0x04808000 + (off)))

extern void FUN_00dd48a8(int code);

void WlIntr_TxStart(void)
{
    WlTxState *tx = &WL_WORK->tx;

    WL_REG(0x10) = 0x80;
    if (WL_WORK->features & 0x20) {
        unsigned int st = WL_REG(0x214) & 0xff;
        unsigned short count = WL_REG(0x268);
        if (st >= 3 && st <= 5
            && count >= (((u32)tx->slot[4].macFrame >> 1) & 0xfff)
            && count <= (((u32)tx->slot[2].macFrame >> 1) & 0xfff)) {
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
