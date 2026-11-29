// decomp: module=arm7 addr=0x022decf0 name=WlTx_ResetQueue
// flags: -O4,s -noThumb
//
// Under the IRQ lock: resets TX queue `queue` in W_TXREQ_RESET (bit from
// G_023169A8) and, if a frame is in flight, copies two fields of its
// descriptor back into the frame.

typedef struct WlTxDesc {
    unsigned short status;          /* +0x00 */
    unsigned char pad0[2];
    unsigned short unk_04;          /* +0x04 */
    unsigned char pad1[0x1a];
    unsigned short unk_20;
    unsigned short unk_22;          /* +0x22 */
} WlTxDesc;

typedef struct WlTxFrame {
    unsigned char pad0[8];
    unsigned short result;          /* +0x08 */
    unsigned char pad1[2];
    unsigned short unk_0c;          /* +0x0c */
    unsigned char pad2[6];
    unsigned short flags;           /* +0x14 */
    unsigned char pad3[0x14];
    unsigned short unk_2a;          /* +0x2a */
} WlTxFrame;

typedef struct WlTxQueue {
    unsigned short busy;            /* +0x00 */
    unsigned char pad0[6];
    WlTxDesc *desc;                 /* +0x08 */
    WlTxFrame *frame;               /* +0x0c */
    void (*callback)(WlTxFrame *frame, int arg);  /* +0x10 */
} WlTxQueue;

typedef struct WlWork {
    unsigned char pad0[0x42c];
    WlTxQueue txQueue[1];           /* +0x42c */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

#define REG_W_TXREQ_RESET (*(volatile unsigned short *)0x048080b4)

extern const unsigned short G_023169A8[];
extern int FUN_037c9084(int mask);
extern void FUN_037c904c(int saved);

void WlTx_ResetQueue(unsigned int queue)
{
    WlTxQueue *q = &WL_WORK->txQueue[queue];
    int saved = FUN_037c9084(0x1000000);

    REG_W_TXREQ_RESET = G_023169A8[queue];
    if (q->busy != 0) {
        if (!(q->frame->flags & 0x4000)) {
            q->frame->unk_0c = q->desc->unk_04;
        }
        q->frame->unk_2a = q->desc->unk_22;
    }
    FUN_037c904c(saved);
}
