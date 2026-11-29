// decomp: module=arm7 addr=0x022ded7c name=WlTx_CancelAid
// flags: -O4,s -noThumb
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

extern unsigned short FUN_022da108(unsigned int aid);
extern WlTxNode *FUN_037c5b10(WlTxNode *node);
extern void WlWork_ReleaseStationRef(WlTxFrame *frame);
extern void WlWork_AddStationRef(WlTxFrame *frame);
extern void FUN_022dded8(WlTxList *list, WlTxNode *node);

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
        node = WL_WORK->txList[q].head;
        if (node == WL_LIST_END) {
            continue;
        }
        do {
            next = FUN_037c5b10(node);
            frame = &node->frame;
            if (frame->aid == aid) {
                if (q == 1 || frame == WL_WORK->txQueue[q].frame) {
                    WlWork_ReleaseStationRef(frame);
                    frame->aid = 0;
                    WlWork_AddStationRef(frame);
                } else {
                    frame->result = 2;
                    WlWork_ReleaseStationRef(frame);
                    FUN_022dded8(&WL_WORK->txList[q], node);
                    if (!removed) {
                        removed = 1;
                    }
                }
            }
            node = next;
        } while (node != WL_LIST_END);
    }
}
