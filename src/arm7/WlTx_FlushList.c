// decomp: module=arm7 addr=0x022df00c name=WlTx_FlushList
// flags: -O4,s -noThumb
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

typedef struct WlTxList {
    WlTxNode *head;                 /* +0x0 */
    unsigned char pad[8];
} WlTxList;

typedef struct WlTxQueue {
    unsigned char pad0[0xc];
    WlTxFrame *frame;               /* +0x0c */
    unsigned char pad1[4];
} WlTxQueue;

typedef struct WlWork {
    unsigned char pad0[0x194];
    WlTxList txList[3];             /* +0x194 */
    unsigned char pad1[0x42c - 0x194 - 3 * sizeof(WlTxList)];
    WlTxQueue txQueue[3];           /* +0x42c */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern WlTxNode *FUN_037c5b10(WlTxNode *node);
extern void WlWork_ReleaseStationRef(WlTxFrame *frame);
extern void FUN_022dded8(WlTxList *list, WlTxNode *node);

void WlTx_FlushList(unsigned int q, int unlink)
{
    WlTxNode *node;
    WlTxNode *next;

    node = WL_WORK->txList[q].head;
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
            FUN_022dded8(&WL_WORK->txList[q], node);
        }
        node = next;
    } while (node != WL_LIST_END);
}
