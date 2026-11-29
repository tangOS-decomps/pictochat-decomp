// decomp: module=arm7 addr=0x022de318 name=WlTx_CompleteList0
// flags: -O4,s -noThumb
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

typedef struct WlTxList {
    WlTxNode *head;                 /* +0x0 */
    unsigned char pad[4];
    unsigned short count;           /* +0x8 */
    unsigned char pad2[2];
} WlTxList;

typedef struct WlBssInfo {
    unsigned char pad0[8];
    unsigned short state;           /* +0x08 */
    unsigned char pad1[2];
    unsigned short mode;            /* +0x0c */
    unsigned short unk_0e;          /* +0x0e */
    unsigned char pad2[0x78];
    unsigned short unk_88;          /* +0x88 */
    unsigned char pad3[4];
    unsigned short unk_8e;          /* +0x8e */
} WlBssInfo;

typedef struct WlWork {
    unsigned char pad0[0x194];
    WlTxList txList[3];             /* +0x194 */
    unsigned char pad1[0x344 - 0x194 - 3 * sizeof(WlTxList)];
    WlBssInfo bss;                  /* +0x344 */
    unsigned char pad2[0x42c - 0x344 - sizeof(WlBssInfo)];
    unsigned short txBusy0;         /* +0x42c */
    unsigned char pad3[0x53c - 0x42e];
    unsigned int txOkCount;         /* +0x53c */
    unsigned int txErrorCount;      /* +0x540 */
    unsigned char pad4[8];
    unsigned int txUnicastCount;    /* +0x54c */
    unsigned int txMulticastCount;  /* +0x550 */
    unsigned int txProtectedCount;      /* +0x554 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void WlWork_ReleaseStationRef(WlTxFrame *frame);
extern void FUN_022dded8(WlTxList *list, WlTxNode *node);
extern int WlWork_GetTxPendingBit(unsigned int aid);
extern void WlWork_ClearStationFlag(unsigned int aid);
extern void FUN_022ddf10(int arg);
extern int FUN_022da108(unsigned int value);
extern void WlHw_SetPowerState(int arg);

void WlTx_CompleteList0(WlTxFrame *frame, int startNext)
{
    WlWork *work = WL_WORK;
    WlTxList *list = &work->txList[0];
    WlBssInfo *bss = &work->bss;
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
    WL_WORK->txBusy0 = 0;

    if (WlWork_GetTxPendingBit(frame->aid) && !(frame->frameCtrl.raw & 0x2000 /* more data */)) {
        WlWork_ClearStationFlag(frame->aid);
    }
    if (startNext) {
        if (list->count != 0) {
            FUN_022ddf10(0);
        } else if ((bss->mode == 2 || bss->mode == 3) && bss->state == 0x40 && bss->unk_0e != 0 &&
                   !FUN_022da108(bss->unk_88) && bss->unk_8e == 0) {
            WlHw_SetPowerState(1);
        }
    }
}
