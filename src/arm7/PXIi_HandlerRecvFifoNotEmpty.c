// decomp: module=arm7 addr=0x022c7470 name=PXIi_HandlerRecvFifoNotEmpty
// flags: -O4,s

// Receive irq handler: drains the FIFO and hands each word to its tag's callback.
// Words for a tag with no callback are bounced back with the error bit set.

#pragma thumb on

typedef union PXIFifoMessage {
    unsigned int raw;
    struct {
        unsigned int tag : 5;
        unsigned int err : 1;
        unsigned int data : 26;
    } e;
} PXIFifoMessage;

typedef void (*PXIFifoCallback)(int tag, unsigned int data, int err);

extern int FUN_022c6f28(void);
extern void FUN_022c6f34(int state);
extern int PXIi_SetToFifo(unsigned int data);
extern PXIFifoCallback G_0380525c[32];

#define REG_PXI_SUBP_FIFO_CNT   (*(volatile unsigned short *)0x04000184)
#define REG_PXI_RECV_FIFO       (*(volatile unsigned int *)0x04100000)

void PXIi_HandlerRecvFifoNotEmpty(void)
{
    PXIFifoMessage msg;
    int ret;
    int tag;

    while (1) {
        if (REG_PXI_SUBP_FIFO_CNT & 0x4000) {
            REG_PXI_SUBP_FIFO_CNT |= 0xc000;
            ret = -3;
        } else {
            int e = FUN_022c6f28();
            if (REG_PXI_SUBP_FIFO_CNT & 0x100) {
                FUN_022c6f34(e);
                ret = -4;
            } else {
                msg.raw = REG_PXI_RECV_FIFO;
                FUN_022c6f34(e);
                ret = 0;
            }
        }
        if (ret == -4)
            break;
        if (ret == -3)
            continue;
        tag = msg.e.tag;
        if (tag) {
            if (G_0380525c[tag]) {
                G_0380525c[tag](tag, msg.e.data, msg.e.err);
            } else if (!msg.e.err) {
                msg.e.err = 1;
                (void)PXIi_SetToFifo(msg.raw);
            }
        }
    }
}
