// decomp: module=arm7 addr=0x022c7428 name=PXIi_SetToFifo
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

// Pushes one word into the send FIFO. Returns 0, -1 on a FIFO error, -2 when full.

#pragma thumb on

// Thumb veneers to OS_DisableInterrupts / OS_RestoreInterrupts.
extern u32 FUN_022c6f28(void);
extern void FUN_022c6f34(u32 state);

int PXIi_SetToFifo(u32 data)
{
    u32 e;

    if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_ERR) {
        REG_PXI_FIFO_CNT |= PXI_FIFO_CNT_E | PXI_FIFO_CNT_ERR;
        return PXI_FIFO_FAIL_SEND_ERR;
    }
    e = FUN_022c6f28();
    if (REG_PXI_FIFO_CNT & PXI_FIFO_CNT_SEND_FULL) {
        FUN_022c6f34(e);
        return PXI_FIFO_FAIL_SEND_FULL;
    }
    REG_PXI_SEND_FIFO = data;
    FUN_022c6f34(e);
    return PXI_FIFO_SUCCESS;
}
