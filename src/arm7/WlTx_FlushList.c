// decomp: module=arm7 addr=0x022df00c name=WlTx_FlushList
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Completes every frame on TX list `q` with result 2 (lists other than 2 also
// pass through WlWork_ReleaseStationRef first) and, when `unlink` is set, unlinks it.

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

extern WlTxNode *FUN_037c5b10(WlTxNode *node);
extern void WlWork_ReleaseStationRef(WlTxFrame *frame);
extern void FUN_022dded8(BufList *list, WlTxNode *node);

void WlTx_FlushList(unsigned int q, int unlink)
{
    WlTxNode *node;
    WlTxNode *next;

    node = (WlTxNode *)WL_WORK->buf.txList[q].head;
    if (node == WL_LIST_END) {
        return;
    }
    do {
        next = FUN_037c5b10(node);
        if (q != 2) {
            WlWork_ReleaseStationRef(&node->frame);
        }
        node->frame.result = 2;
        if (unlink) {
            FUN_022dded8(&WL_WORK->buf.txList[q], node);
        }
        node = next;
    } while (node != WL_LIST_END);
}
