// decomp: module=arm7 addr=0x022de318 name=WlTx_CompleteList0
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// TX-complete handler for list 0: counts the frame (ok/error, group/unicast by
// the destination address bit 0, protected), unlinks it, calls WlWork_ClearStationFlag
// for the AID unless "more data" is set, and optionally starts the next send.

typedef struct WlTxFrame {
    unsigned short unk_00;
    unsigned short aid;             /* +0x02 */
    unsigned char pad0[4];
    unsigned short result;          /* +0x08 */
    unsigned char pad1[0xa];
    union {
        unsigned short raw;
        struct {
            unsigned short f0 : 8;
            unsigned short toDs : 1;
            unsigned short f9 : 5;
            unsigned short protectedFrame : 1;
            unsigned short f15 : 1;
        } bits;
    } frameCtrl;                    /* +0x14, 802.11 frame control */
    unsigned char pad2[2];
    unsigned short addr1;           /* +0x18 */
    unsigned char pad3[0xa];
    unsigned short addr3;           /* +0x24 */
} WlTxFrame;

typedef struct WlTxNode {
    unsigned char link[0x10];
    WlTxFrame frame;                /* +0x10 */
} WlTxNode;

extern void WlWork_ReleaseStationRef(WlTxFrame *frame);
extern void FUN_022dded8(BufList *list, WlTxNode *node);
extern int WlWork_GetTxPendingBit(unsigned int aid);
extern void WlWork_ClearStationFlag(unsigned int aid);
extern void FUN_022ddf10(int arg);
extern int FUN_022da108(unsigned int value);
extern void WlHw_SetPowerState(int arg);

void WlTx_CompleteList0(WlTxFrame *frame, int startNext)
{
    WlWork *work = WL_WORK;
    BufList *list = &work->buf.txList[0];
    WlMacState *bss = &work->mac;
    WlTxNode *node = (WlTxNode *)((unsigned char *)frame - 0x10);

    WlWork_ReleaseStationRef(frame);
    if (!(frame->result & 2)) {
        work->txOkCount++;
        if (frame->frameCtrl.bits.toDs) {
            if (frame->addr3 & 1) {
                work->txMulticastCount++;
            } else {
                work->txUnicastCount++;
            }
        } else {
            if (frame->addr1 & 1) {
                work->txMulticastCount++;
            } else {
                work->txUnicastCount++;
            }
        }
    } else {
        work->txErrorCount++;
    }
    if (frame->frameCtrl.bits.protectedFrame) {
        work->txProtectedCount++;
    }
    FUN_022dded8(list, node);
    WL_WORK->tx.slot[0].active = 0;

    if (WlWork_GetTxPendingBit(frame->aid) && !(frame->frameCtrl.raw & 0x2000 /* more data */)) {
        WlWork_ClearStationFlag(frame->aid);
    }
    if (startNext) {
        if (list->count != 0) {
            FUN_022ddf10(0);
        } else if ((bss->mode == 2 || bss->mode == 3) && bss->state == 0x40 && bss->powerMgtMode != 0 &&
                   !FUN_022da108(bss->targetAid) && bss->unk_8e == 0) {
            WlHw_SetPowerState(1);
        }
    }
}
