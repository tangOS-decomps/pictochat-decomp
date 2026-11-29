// decomp: module=arm7 addr=0x022deb1c name=WlTx_ResetHw
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Under the IRQ lock: unless work flag bit 7 is set, calls WlHw_StopUnlessBusy(0);
// then writes 0xc0 to W register 0xb4 and marks TX slots 4 and 5 idle.

#define REG_W_TXREQ_RESET (*(volatile unsigned short *)0x048080b4)

extern int FUN_037c9084(int mask);
extern void FUN_037c904c(int saved);
extern void WlHw_StopUnlessBusy(int value);

void WlTx_ResetHw(void)
{
    WlTxState *tx = &WL_WORK->tx;
    int saved = FUN_037c9084(0x1000000);

    if (!WL_WORK->cfg.bit7) {
        WlHw_StopUnlessBusy(0);
    }
    REG_W_TXREQ_RESET = 0xc0;
    tx->slot[4].active = 0;
    tx->slot[5].active = 0;
    FUN_037c904c(saved);
}
