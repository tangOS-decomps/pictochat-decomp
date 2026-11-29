// decomp: module=arm7 addr=0x022d8f8c name=WlTx_CheckQueueGuards
// flags: -O4,s -noThumb

// Checks the guard words of each transmit queue's frame (WlMem_MarkBuffer
// returns 1 when they had been overwritten and re-stamps them) and reloads
// what was lost. A parent rebuilds its beacon (queue 6) and reloads queue 2;
// a child re-sends its PS-Poll when queue 2 was hit. Queues 1 and 0 are
// checked in every mode. Finally the MAC is restarted if it was left stopped.

typedef struct WlTxQueue {
    unsigned short count;           /* +0x0 */
    unsigned short pad2[3];
    void *frame;                    /* +0x8 */
    int length;                     /* +0xc */
    int pad10;
} WlTxQueue;

typedef struct WlGuardParam {
    unsigned char pad0[0x6a];
    unsigned short aid;             /* +0x3ae */
    unsigned char pad6c[0xb8 - 0x6c];
    unsigned short reloadCount;     /* +0x3fc */
} WlGuardParam;

extern int WlMem_MarkBuffer(WlTxQueue *q);
extern void WlHw_StopMac(void);
extern void WlTx_ReloadQueue(WlTxQueue *q);
extern void FUN_022df220(void);
extern void WlTx_BuildPsPoll(unsigned short aid);

void WlTx_CheckQueueGuards(void)
{
    unsigned char *w = *(unsigned char **)0x0380fff4;
    WlGuardParam *param = (WlGuardParam *)(w + 0x344);
    WlTxQueue *txq = (WlTxQueue *)(w + 0x42c);

    switch (*(unsigned short *)(w + 0x350)) {
    case 1:
        if (WlMem_MarkBuffer(&txq[6])) {
            WlHw_StopMac();
            FUN_022df220();
        }
        if (WlMem_MarkBuffer(&txq[2])) {
            WlTx_ReloadQueue(&txq[2]);
        }
        break;
    case 2:
        WlMem_MarkBuffer(&txq[5]);
        if (WlMem_MarkBuffer(&txq[2])) {
            if (txq[2].count != 0) {
                WlHw_StopMac();
            }
            WlTx_BuildPsPoll(param->aid);
            param->reloadCount++;
        }
        break;
    case 3:
        break;
    }

    if (WlMem_MarkBuffer(&txq[1])) {
        WlTx_ReloadQueue(&txq[1]);
    }
    if (WlMem_MarkBuffer(&txq[0])) {
        WlTx_ReloadQueue(&txq[0]);
    }
    if (*(volatile unsigned short *)0x04808004 == 0) {
        *(volatile unsigned short *)0x04808004 = 1;
    }
}
