// decomp: module=arm7 addr=0x022c301c name=WlTx_CompleteSlots
// flags: -O4,s -noThumb

// Walks TX slots 2, 1, 0 and finishes every active one whose W_TXBUF_LOC
// slot the hardware has released: copies the TX status back to the request,
// accounts the retries, and calls the slot's done callback (3 = no request,
// 2 = sent, 1 = resent after a zero WEP ICV). A zero ICV with the feature bit
// set resets the WEP counter and either re-queues the frame or re-arms the
// slot.

#include "include/wl_mac_regs.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlTxObj {
    unsigned char pad[8];
    u16 status;             /* +0x8 */
    unsigned char pad1[2];
    u16 retries;            /* +0xc */
    unsigned char pad2[6];
    u16 frameCtrl;          /* +0x14 */
} WlTxObj;

typedef struct WlTxFrame {
    u16 txStatus;           /* +0x0 */
    unsigned char pad[2];
    u16 retryCount;         /* +0x4 */
    unsigned char pad1[4];
    u16 bodyLen;            /* +0xa */
    u16 frameCtrl;          /* +0xc */
} WlTxFrame;

typedef void (*WlTxDoneFunc)(void *arg, int result);

typedef struct WlTxSlot {
    u16 active;
    unsigned char pad[2];
    u16 doneCount;          /* +0x4 */
    unsigned char pad1[2];
    WlTxFrame *frame;       /* +0x8 */
    WlTxObj *obj;           /* +0xc */
    WlTxDoneFunc done;      /* +0x10 */
} WlTxSlot;

typedef struct WlTxState {
    WlTxSlot slot[3];       /* work+0x42c */
    unsigned char pad[0xae - 0x3c];
    u16 wepRetryCount;      /* work+0x4da */
} WlTxState;

typedef struct WlMacState {
    unsigned char pad[0xba];
    u16 wepErrorCount;      /* work+0x3fe */
} WlMacState;

typedef struct WlWork {
    unsigned char pad[0x690];
    u16 features;           /* +0x690 */
} WlWork;

#define WL_WORK         (*(WlWork **)0x0380fff4)
#define W_TXBUF_LOC(n)  WL_MAC_REG(0x0a0 + (n) * 4)

extern u32 FUN_00dd9ab8(WlTxObj *obj);

void WlTx_CompleteSlots(void)
{
    WlWork *work = WL_WORK;
    WlTxState *tx = (WlTxState *)((u8 *)work + 0x42c);
    WlMacState *mac = (WlMacState *)((u8 *)work + 0x344);
    WlTxSlot *slot;
    WlTxFrame *frame;
    u16 *icv;
    int i;

    for (i = 2; i >= 0; i--) {
        slot = &tx->slot[i];
        if (W_TXBUF_LOC(i) & 0x8000)
            continue;
        if (slot->active == 0)
            continue;
        if (slot->obj != 0) {
            slot->obj->status = slot->frame->txStatus;
            slot->obj->frameCtrl = slot->frame->frameCtrl;
            frame = slot->frame;
            if (frame->frameCtrl & 0x4000) {
                if (WL_WORK->features & 8) {
                    icv = (u16 *)((u32)((u8 *)&frame->frameCtrl + frame->bodyLen - 7) & ~1);
                    if (icv[0] == 0 && icv[1] == 0) {
                        W_WEP_CNT = 0;
                        W_WEP_CNT = 0x8000;
                        mac->wepErrorCount++;
                        if (FUN_00dd9ab8(slot->obj)) {
                            slot->obj->status = 2;
                            slot->doneCount++;
                            tx->wepRetryCount++;
                            slot->done(slot->obj, 1);
                        } else {
                            slot->obj->retries = 0;
                            W_TXBUF_LOC(i) |= 0x8000;
                        }
                        continue;
                    }
                }
                slot->obj->retries += frame->retryCount & 0xff;
            } else {
                slot->obj->retries = frame->retryCount & 0xff;
            }
            slot->doneCount++;
            slot->done(slot->obj, 2);
        } else {
            slot->doneCount++;
            slot->done(slot->frame, 3);
        }
    }
}
