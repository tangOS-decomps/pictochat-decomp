// decomp: module=arm7 addr=0x022d9860 name=WlTx_CheckReplyQueue
// flags: -O4,s -noThumb

// Checks the multiplay reply queue. A frame marked as loaded (2) whose MAC
// memory address no longer matches W_TXBUF_REPLY1 (0x04808094) is dropped
// back to pending (1) and bit 0 is returned; a pending frame whose first
// halfword has bit 0 set goes to FUN_022dead4 and bit 1 is returned.

typedef struct WlTxQueue {
    unsigned short state;           /* +0x0 */
    unsigned short pad2[3];
    unsigned int frame;             /* +0x8 */
} WlTxQueue;

extern void FUN_022dead4(WlTxQueue *q);

int WlTx_CheckReplyQueue(WlTxQueue *q)
{
    int result = 0;

    if (q->state == 2) {
        if ((((q->frame & 0x3fff) >> 1) | 0x8000) != *(volatile unsigned short *)0x04808094) {
            q->state = 1;
            result |= 1;
        }
    }
    if (q->state == 1 && (*(unsigned short *)q->frame & 1)) {
        FUN_022dead4(q);
        result |= 2;
    }
    return result;
}
