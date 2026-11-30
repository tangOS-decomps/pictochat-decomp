// decomp: module=arm7 addr=0x022c301c name=WlTx_CompleteSlots
// flags: -O4,s -noThumb

// Walks TX slots 2, 1, 0 and finishes every active one whose W_TXBUF_LOC
// slot the hardware has released: copies the TX status back to the request,
// accounts the retries, and calls the slot's done callback (3 = no request,
// 2 = sent, 1 = resent after a zero WEP ICV). A zero ICV with the feature bit
// set resets the WEP counter and either re-queues the frame or re-arms the
// slot.

#include "include/wl_work_arm7.h"
#include "include/wl_mac_regs.h"

// The driver frame a slot was loaded from.
typedef struct WlTxFrame {
    unsigned char pad[8];
    u16 status;             /* +0x8 */
    unsigned char pad1[2];
    u16 retries;            /* +0xc */
    unsigned char pad2[6];
    u16 frameCtrl;          /* +0x14 */
} WlTxFrame;

#define W_TXBUF_LOC(n)  WL_MAC_REG(0x0a0 + (n) * 4)

extern u32 FUN_00dd9ab8(WlTxFrame *frame);

void WlTx_CompleteSlots(void)
{
    WlWork *work = WL_WORK;
    WlTxState *tx = &work->tx;
    WlMacState *mac = &work->mac;
    WlTxSlot *slot;
    WlTxHeader *frame;
    u16 *icv;
    int i;

    for (i = 2; i >= 0; i--) {
        slot = &tx->slot[i];
        if (W_TXBUF_LOC(i) & 0x8000)
            continue;
        if (slot->active == 0)
            continue;
        if (slot->frame != 0) {
            slot->frame->status = slot->macFrame->status;
            slot->frame->frameCtrl = slot->macFrame->frameCtrl;
            frame = slot->macFrame;
            if (frame->frameCtrl & 0x4000) {
                if (WL_WORK->features & 8) {
                    icv = (u16 *)((u32)((u8 *)&frame->frameCtrl + frame->bodyLen - 7) & ~1);
                    if (icv[0] == 0 && icv[1] == 0) {
                        W_WEP_CNT = 0;
                        W_WEP_CNT = 0x8000;
                        mac->wepErrorCount++;
                        if (FUN_00dd9ab8(slot->frame)) {
                            slot->frame->status = 2;
                            slot->doneCount++;
                            tx->requeueCount++;
                            slot->done(slot->frame, 1);
                        } else {
                            slot->frame->retries = 0;
                            W_TXBUF_LOC(i) |= 0x8000;
                        }
                        continue;
                    }
                }
                slot->frame->retries += frame->retryCount & 0xff;
            } else {
                slot->frame->retries = frame->retryCount & 0xff;
            }
            slot->doneCount++;
            slot->done(slot->frame, 2);
        } else {
            slot->doneCount++;
            slot->done(slot->macFrame, 3);
        }
    }
}
