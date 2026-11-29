// decomp: module=arm7 addr=0x022c355c name=WlTx_CompleteCmd
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nds/types.h"

// Finishes the command frame in TX slot 3: drains pending RX first when the
// frame's sequence number no longer matches the request, adds its retries
// to the running total, records the sequence, frees the slot and hands the
// request back to the task list.

typedef struct WlCmdReq {
    unsigned char pad[0x10];
    u16 seq;                /* +0x10 */
    u16 seqDiff;            /* +0x12 */
} WlCmdReq;

extern void WlRx_DrainBuffer(void);
extern void FUN_00dd36f0(void);
extern void WlTask_ReturnRequest(void *list, void *req);

void WlTx_CompleteCmd(void)
{
    WlTxState *tx = &WL_WORK->tx;
    u32 retries;

    if (tx->slot[WL_TX_SLOT_CMD].active == 0)
        return;
    if (tx->cmdReq->seq != tx->slot[WL_TX_SLOT_CMD].macFrame->clientBits)
        WlRx_DrainBuffer();
    retries = tx->slot[WL_TX_SLOT_CMD].macFrame->retryCount & 0xff;
    if (retries != 0)
        WL_WORK->cmdRetryTotal += retries;
    else
        WL_WORK->cmdRetryTotal += 1;
    tx->slot[WL_TX_SLOT_CMD].doneCount++;
    tx->cmdReq->seqDiff = tx->cmdReq->seq ^ tx->slot[WL_TX_SLOT_CMD].macFrame->clientBits;
    tx->lastCmdSeq = tx->cmdReq->seq;
    tx->slot[WL_TX_SLOT_CMD].active = 0;
    if (WL_WORK->mac.unk_a6 != 0)
        FUN_00dd36f0();
    WlTask_ReturnRequest(&WL_WORK->buf.allocList, tx->cmdReq);
}
