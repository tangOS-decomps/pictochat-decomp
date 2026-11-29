// decomp: module=arm7 addr=0x022d8f40 name=WlTx_ReloadQueue
// flags: -O4,s -noThumb

// If the transmit queue still holds a frame, stops the MAC and copies the
// frame back into MAC memory, counting the reload at +0x3fc.

typedef struct WlTxQueue {
    unsigned short count;           /* +0x0 */
    unsigned short pad2[3];
    void *frame;                    /* +0x8 */
    int length;                     /* +0xc */
    int pad10;
} WlTxQueue;

typedef struct WlReloadWork {
    unsigned char pad[0x3fc];
    unsigned short reloadCount;     /* +0x3fc */
} WlReloadWork;

extern void WlHw_StopMac(void);
extern void WlTx_CopyFrameToMac(void *frame, int length);

void WlTx_ReloadQueue(WlTxQueue *q)
{
    if (q->count != 0) {
        WlHw_StopMac();
        WlTx_CopyFrameToMac(q->frame, q->length - 0x10);
        (*(WlReloadWork **)0x0380fff4)->reloadCount++;
    }
}
