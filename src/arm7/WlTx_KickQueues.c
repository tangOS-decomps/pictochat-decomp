// decomp: module=arm7 addr=0x022c3638 name=WlTx_KickQueues
// flags: -O4,s -noThumb

// Restarts transmission: with the listen counter at zero and queue 2 holding
// frames, only queue 2 is kicked. Otherwise W_TXREQ_SET gets loc3 (8) when
// no peer is still owed a reply, then loc1+loc2 (5), and each non-empty
// queue is started, highest first.

#include "include/wl_work_arm7.h"
#include "include/wl_mac_regs.h"

#define W_LISTENCOUNT   WL_MAC_REG(0x088)

extern void FUN_00dd9730(int queue);

void WlTx_KickQueues(void)
{
    WlWork *work = WL_WORK;
    WlBufMan *buf = &work->buf;

    if (W_LISTENCOUNT == 0 && buf->txList[2].count != 0) {
        W_TXREQ_SET = 8;
        FUN_00dd9730(2);
        return;
    }
    if ((work->masks.activeMask & ~work->masks.assocMask) == 0) {
        W_TXREQ_SET = 8;
        if (buf->txList[2].count != 0)
            FUN_00dd9730(2);
    }
    W_TXREQ_SET = 5;
    if (buf->txList[1].count != 0)
        FUN_00dd9730(1);
    if (buf->txList[0].count != 0)
        FUN_00dd9730(0);
}
