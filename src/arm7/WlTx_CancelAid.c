// decomp: module=arm7 addr=0x022ded7c name=WlTx_CancelAid
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Walks the three TX lists and cancels every frame addressed to `aid`. A frame
// on list 1, or the one its queue is sending, only loses its AID; any other is
// completed with result 2 and unlinked. `removed` is set but never read; the
// ROM keeps it.

#define WL_LIST_END ((WlTxNode *)-1)

typedef struct WlTxFrame {
    unsigned short unk_00;
    unsigned short aid;             /* +0x02 */
    unsigned char pad0[4];
    unsigned short result;          /* +0x08 */
} WlTxFrame;

typedef struct WlTxNode {
    unsigned char link[0x10];
    WlTxFrame frame;                /* +0x10 */
} WlTxNode;

extern unsigned short FUN_022da108(unsigned int aid);
extern WlTxNode *FUN_037c5b10(WlTxNode *node);
extern void WlWork_ReleaseStationRef(WlTxFrame *frame);
extern void WlWork_AddStationRef(WlTxFrame *frame);
extern void FUN_022dded8(BufList *list, WlTxNode *node);

void WlTx_CancelAid(unsigned short aid)
{
    WlTxNode *node;
    WlTxNode *next;
    WlTxFrame *frame;
    int removed = 0;
    unsigned int q;

    if (!FUN_022da108(aid)) {
        return;
    }
    for (q = 0; q < 3; q++) {
        node = (WlTxNode *)WL_WORK->buf.txList[q].head;
        if (node == WL_LIST_END) {
            continue;
        }
        do {
            next = FUN_037c5b10(node);
            frame = &node->frame;
            if (frame->aid == aid) {
                if (q == 1 || frame == WL_WORK->tx.slot[q].frame) {
                    WlWork_ReleaseStationRef(frame);
                    frame->aid = 0;
                    WlWork_AddStationRef(frame);
                } else {
                    frame->result = 2;
                    WlWork_ReleaseStationRef(frame);
                    FUN_022dded8(&WL_WORK->buf.txList[q], node);
                    if (!removed) {
                        removed = 1;
                    }
                }
            }
            node = next;
        } while (node != WL_LIST_END);
    }
}
