// decomp: module=arm7 addr=0x022c3638 name=WlTx_KickQueues
// flags: -O4,s -noThumb

// Restarts transmission: with the listen counter at zero and queue 2 holding
// frames, only queue 2 is kicked. Otherwise W_TXREQ_SET gets loc3 (8) when
// no peer is still owed a reply, then loc1+loc2 (5), and each non-empty
// queue is started, highest first.

#include "include/wl_mac_regs.h"

typedef unsigned short u16;

typedef struct WlTxQueue {
    u16 count;
    unsigned char pad[0xa];
} WlTxQueue;

typedef struct WlTxQueues {
    unsigned char pad[0x20];
    WlTxQueue queue[3];     /* work+0x19c */
} WlTxQueues;

typedef struct WlWork {
    unsigned char pad[0x17c];
    WlTxQueues tx;          /* +0x17c */
    unsigned char pad1[0x52e - 0x17c - sizeof(WlTxQueues)];
    u16 unk_52e;            /* +0x52e */
    unsigned char pad2[2];
    u16 unk_532;            /* +0x532 */
} WlWork;

#define WL_WORK         (*(WlWork **)0x0380fff4)
#define W_LISTENCOUNT   WL_MAC_REG(0x088)

extern void FUN_00dd9730(int queue);

void WlTx_KickQueues(void)
{
    WlWork *work = WL_WORK;
    WlTxQueues *tx = &work->tx;

    if (W_LISTENCOUNT == 0 && tx->queue[2].count != 0) {
        W_TXREQ_SET = 8;
        FUN_00dd9730(2);
        return;
    }
    if ((work->unk_52e & ~work->unk_532) == 0) {
        W_TXREQ_SET = 8;
        if (tx->queue[2].count != 0)
            FUN_00dd9730(2);
    }
    W_TXREQ_SET = 5;
    if (tx->queue[1].count != 0)
        FUN_00dd9730(1);
    if (tx->queue[0].count != 0)
        FUN_00dd9730(0);
}
