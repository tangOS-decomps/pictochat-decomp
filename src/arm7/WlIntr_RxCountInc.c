// decomp: module=arm7 addr=0x022c2134 name=WlIntr_RxCountInc
// flags: -O4,s -noThumb

// RX-statistics increment interrupt (W_IF bit 2). With feature bit 3 it
// watches for a TX request that stays pending: after more than 12 ticks it
// restarts the WEP engine and counts a hang. With feature bit 0 it pulls the
// RX write pointer back into the buffer when it has run outside it.
#include "include/wl_work_arm7.h"
#include "include/nds/types.h"
#include "include/wl_mac_regs.h"

#define W_RXBUF_BEGIN           WL_MAC_REG(0x050)
#define W_RXBUF_END             WL_MAC_REG(0x052)
#define W_RXBUF_WRCSR           WL_MAC_REG(0x054)
#define W_RXBUF_WR_ADDR         WL_MAC_REG(0x056)
#define W_RXBUF_READCSR         WL_MAC_REG(0x05a)
#define W_TXREQ_READ            WL_MAC_REG(0x0b0)
#define W_X_19C                 WL_MAC_REG(0x19c)
#define W_RXSTAT_INC_IF         WL_MAC_REG(0x1a8)

extern void FUN_00dd47ac(void);

void WlIntr_RxCountInc(void)
{
    WlWork *work = WL_WORK;
    WlRxState *watch;
    WlTxSlot *slot;
    u16 incIf;
    u16 txreq;
    u16 n;

    W_IF = 4;
    watch = &work->rx;
    slot = work->tx.slot;
    incIf = W_RXSTAT_INC_IF;

    if ((WL_WORK->features & 8) && (incIf & 0x400)) {
        txreq = W_TXREQ_READ;
        if (!((txreq & 1) && slot[0].active != 0)
         && !((txreq & 4) && slot[1].active != 0)
         && !((txreq & 8) && slot[2].active != 0)
         && !(W_X_19C & 1)) {
            W_WEP_CNT = 0;
            W_WEP_CNT = 0x8000;
            watch->wepWatchTicks = 0;
        } else {
            n = watch->wepWatchTicks++;
            if (n > 0xc) {
                watch->wepWatchTicks = 0;
                W_WEP_CNT = 0;
                W_WEP_CNT = 0x8000;
                WL_WORK->mac.wepErrorCount++;
            }
        }
    }

    if ((WL_WORK->features & 1) && (incIf & 0x60)) {
        u16 wr = W_RXBUF_WRCSR;
        if (wr >= (W_RXBUF_END - 0x4000) / 2 || wr < (W_RXBUF_BEGIN - 0x4000) / 2) {
            W_RXBUF_WR_ADDR = W_RXBUF_READCSR;
            W_RXCNT = 0x8001;
        }
        FUN_00dd47ac();
    }
}
