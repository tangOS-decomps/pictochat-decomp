// decomp: module=arm7 addr=0x022c355c name=WlTx_CompleteCmd
// flags: -O4,s -noThumb

// Finishes the command frame in TX slot 3: drains pending RX first when the
// frame's sequence number no longer matches the request, adds its retries
// to the running total, records the sequence, frees the slot and hands the
// request back to the task list.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlTxFrame {
    unsigned char pad[2];
    u16 seq;                /* +0x2 */
    u16 retryCount;         /* +0x4 */
} WlTxFrame;

typedef struct WlCmdReq {
    unsigned char pad[0x10];
    u16 seq;                /* +0x10 */
    u16 seqDiff;            /* +0x12 */
} WlCmdReq;

typedef struct WlTxSlot {
    u16 active;
    unsigned char pad[2];
    u16 doneCount;          /* +0x4 */
    unsigned char pad1[2];
    WlTxFrame *frame;       /* +0x8 */
    void *obj;              /* +0xc */
    void *done;             /* +0x10 */
} WlTxSlot;

typedef struct WlTxState {
    WlTxSlot slot[4];       /* work+0x42c */
    unsigned char pad[0x90 - 0x50];
    WlCmdReq *cmdReq;       /* work+0x4bc */
    unsigned char pad1[0xa0 - 0x94];
    u16 lastCmdSeq;         /* work+0x4cc */
} WlTxState;

typedef struct WlWork {
    unsigned char pad[0x188];
    unsigned char taskList[0x3ea - 0x188];  /* +0x188 */
    u16 unk_3ea;            /* +0x3ea */
    unsigned char pad1[0x5a0 - 0x3ec];
    u32 cmdRetryTotal;      /* +0x5a0 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void WlRx_DrainBuffer(void);
extern void FUN_00dd36f0(void);
extern void WlTask_ReturnRequest(void *list, void *req);

void WlTx_CompleteCmd(void)
{
    WlTxState *tx = (WlTxState *)((u8 *)WL_WORK + 0x42c);
    u32 retries;

    if (tx->slot[3].active == 0)
        return;
    if (tx->cmdReq->seq != tx->slot[3].frame->seq)
        WlRx_DrainBuffer();
    retries = tx->slot[3].frame->retryCount & 0xff;
    if (retries != 0)
        WL_WORK->cmdRetryTotal += retries;
    else
        WL_WORK->cmdRetryTotal += 1;
    tx->slot[3].doneCount++;
    tx->cmdReq->seqDiff = tx->cmdReq->seq ^ tx->slot[3].frame->seq;
    tx->lastCmdSeq = tx->cmdReq->seq;
    tx->slot[3].active = 0;
    if (WL_WORK->unk_3ea != 0)
        FUN_00dd36f0();
    WlTask_ReturnRequest(WL_WORK->taskList, tx->cmdReq);
}
