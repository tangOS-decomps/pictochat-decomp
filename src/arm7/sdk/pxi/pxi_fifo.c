// flags: -O4,s
#include "include/nitro/pxi/fifo.h"
#include "include/os_wram_arm7.h"

#pragma push
// One-time PXI FIFO setup: clears the callback table, enables the FIFO and its
// receive irq, then handshakes with the ARM9 over the sync register.

#pragma thumb on

void PXI_InitFifo(void)
{
    PXISystemWork *work = PXI_SYSTEM_WORK;
    u32 e = FUN_022c6f28();
    int i;

    if (PXIi_FifoCtrlInit == 0) {
        PXIi_FifoCtrlInit = 1;
        work->pxiHandleChecker[PXI_PROC_ARM7] = 0;
        for (i = 0; i < PXI_MAX_FIFO_TAG; i++)
            PXIi_FifoRecvCallbackTable[i] = NULL;
        REG_PXI_FIFO_CNT = PXI_FIFO_CNT_SEND_CL | PXI_FIFO_CNT_RECV_RI | PXI_FIFO_CNT_E | PXI_FIFO_CNT_ERR;
        FUN_022c7388(OS_IE_FIFO_RECV);
        FUN_022c09ec(OS_IE_FIFO_RECV, FUN_037fef00);
        FUN_022c09f8(OS_IE_FIFO_RECV);
        // Handshake: count down on the sync register until the ARM9 echoes
        // every value back.
        for (i = 8; i >= 0; i--) {
            REG_PXI_SUBPINTF = (u16)(i << 8);
            FUN_022c7394(1000);
            if ((REG_PXI_SUBPINTF & 15) != i)
                i = 8;
        }
    }
    FUN_022c6f34(e);
}
#pragma pop

#pragma push
// Installs (or clears) the receive callback for `fifotag` and keeps this
// CPU's bit in the shared handle-checker mask in sync, with interrupts held
// off across the pair.
//
// The mask has to be reached through a plain pointer local rather than an
// extern array: with a symbol the compiler folds 0x380 of the 0x38c byte
// offset into the literal-pool word and uses `ldr rX, [base, #0xc]`, while the
// ROM keeps 0x02fffc00 whole in the pool and materialises 0x38c into a
// register (`movs #0xe3; lsls #2`) for a register-offset load.

#pragma thumb on

void PXI_SetFifoRecvCallback(PXIFifoTag fifotag, PXIFifoCallback callback)
{
    PXISystemWork *work = PXI_SYSTEM_WORK;
    u32 state;

    state = FUN_022c6f28();
    PXIi_FifoRecvCallbackTable[fifotag] = callback;
    if (callback != NULL) {
        work->pxiHandleChecker[PXI_PROC_ARM7] |= 1 << fifotag;
    } else {
        work->pxiHandleChecker[PXI_PROC_ARM7] &= ~(1 << fifotag);
    }
    FUN_022c6f34(state);
}
#pragma pop

#pragma push
#pragma thumb on

int PXI_SendWordByFifo(PXIFifoTag fifotag, u32 data, BOOL err)
{
    PXIFifoMessage msg;

    msg.e.tag = fifotag;
    msg.e.err = err;
    msg.e.data = data;
    return PXIi_SetToFifo(msg.raw);
}
#pragma pop
