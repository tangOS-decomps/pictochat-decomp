// decomp: module=arm7 addr=0x022c2e40 name=WlTx_FlushSlots
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

extern void FUN_00dda510(int slot);
extern void WlTask_Add(int prio, int id);

void WlTx_FlushSlots(void)
{
    WlTxSlot *slot = WL_WORK->tx.slot;
    int pending = 0;

    FUN_00dda510(2);
    FUN_00dda510(1);
    FUN_00dda510(0);

    if (slot[2].active) {
        if (slot[2].macFrame->status != 0)
            pending = 1;
        else
            slot[2].active = 0;
    }
    if (slot[1].active) {
        if (slot[1].macFrame->status == 0)
            slot[1].active = 0;
        else
            pending = 1;
    }
    if (slot[0].active) {
        if (slot[0].macFrame->status == 0)
            slot[0].active = 0;
        else
            pending = 1;
    }

    if (pending)
        WlTask_Add(0, 0xe);
    WlTask_Add(0, 0x14);
}
