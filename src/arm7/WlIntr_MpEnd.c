// decomp: module=arm7 addr=0x022c29d4 name=WlIntr_MpEnd
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

extern void FUN_00dd43a0(unsigned short len, void *buf);
extern void WlTask_Add(int prio, int id);
extern unsigned char G_037fa998[];

void WlIntr_MpEnd(int arg)
{
    WlTxState *tx = &WL_WORK->tx;

    *(volatile unsigned short *)0x04808010 = 0x1000;
    if (tx->slot[WL_TX_SLOT_CMD].active == 0)
        return;

    if ((WL_WORK->features & 0x10) && arg != 0) {
        unsigned short b6 = *(volatile unsigned short *)0x048080b6;
        unsigned short st = *(volatile unsigned short *)0x04808214;
        if ((st == 3 || st == 5) && b6 == 0) {
            unsigned int n = 0;
            WlTxHeader *f = tx->slot[WL_TX_SLOT_CMD].macFrame;
            unsigned short bits = f->clientBits;
            while (bits != 0) {
                n += bits & 1;
                bits >>= 1;
            }
            FUN_00dd43a0((unsigned short)(n * (f->body[0] + 10) + 0xc0 + f->bodyLen * 4), G_037fa998);
            WL_WORK->mac.mpEndNoReply++;
            return;
        }
    }
    WlTask_Add(0, 0x10);
}
