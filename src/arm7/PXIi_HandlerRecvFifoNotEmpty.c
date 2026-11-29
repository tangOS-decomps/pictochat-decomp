// decomp: module=arm7 addr=0x022c7470 name=PXIi_HandlerRecvFifoNotEmpty
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

// Receive irq handler: drains the FIFO and hands each word to its tag's callback.
// Words for a tag with no callback are bounced back with the error bit set.

#pragma thumb on

// Thumb veneers to OS_DisableInterrupts / OS_RestoreInterrupts.
extern u32 FUN_022c6f28(void);
extern void FUN_022c6f34(u32 state);

void PXIi_HandlerRecvFifoNotEmpty(void)
{
    PXIFifoMessage msg;
    int ret;
    PXIFifoTag tag;

    while (1) {
        // PXIi_GetFromFifo, inlined.
        if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_ERR) {
            REG_PXI_FIFO_CNT |= PXI_FIFO_CNT_E | PXI_FIFO_CNT_ERR;
            ret = PXI_FIFO_FAIL_RECV_ERR;
        } else {
            u32 e = FUN_022c6f28();
            if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_RECV_EMPTY) {
                FUN_022c6f34(e);
                ret = PXI_FIFO_FAIL_RECV_EMPTY;
            } else {
                msg.raw = REG_PXI_RECV_FIFO;
                FUN_022c6f34(e);
                ret = PXI_FIFO_SUCCESS;
            }
        }
        if (ret == PXI_FIFO_FAIL_RECV_EMPTY)
            break;
        if (ret == PXI_FIFO_FAIL_RECV_ERR)
            continue;
        tag = msg.e.tag;
        if (tag) {
            if (PXIi_FifoRecvCallbackTable[tag]) {
                PXIi_FifoRecvCallbackTable[tag](tag, msg.e.data, msg.e.err);
            } else if (!msg.e.err) {
                // Nobody listens on this tag: bounce the word back as an error.
                msg.e.err = 1;
                (void)PXIi_SetToFifo(msg.raw);
            }
        }
    }
}
