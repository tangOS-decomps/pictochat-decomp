// decomp: module=arm7 addr=0x022decf0 name=WlTx_ResetQueue
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Under the IRQ lock: resets TX queue `queue` in W_TXREQ_RESET (bit from
// G_023169A8) and, if a frame is in flight, copies two fields of its
// descriptor back into the frame.

typedef struct WlTxFrame {
    unsigned char pad0[8];
    unsigned short result;          /* +0x08 */
    unsigned char pad1[2];
    unsigned short unk_0c;          /* +0x0c */
    unsigned char pad2[6];
    unsigned short flags;           /* +0x14 */
    unsigned char pad3[0x14];
    unsigned short unk_2a;          /* +0x2a */
} WlTxFrame;

#define REG_W_TXREQ_RESET (*(volatile unsigned short *)0x048080b4)

extern const unsigned short G_023169A8[];
extern int FUN_037c9084(int mask);
extern void FUN_037c904c(int saved);

void WlTx_ResetQueue(unsigned int queue)
{
    WlTxSlot *q = &WL_WORK->tx.slot[queue];
    int saved = FUN_037c9084(0x1000000);

    REG_W_TXREQ_RESET = G_023169A8[queue];
    if (q->active != 0) {
        if (!(q->frame->flags & 0x4000)) {
            q->frame->unk_0c = q->macFrame->retryCount;
        }
        q->frame->unk_2a = q->macFrame->seqCtrl;
    }
    FUN_037c904c(saved);
}
