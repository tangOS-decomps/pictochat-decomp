// decomp: module=arm7 addr=0x022c72f0 name=PXI_InitFifo
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

// One-time PXI FIFO setup: clears the callback table, enables the FIFO and its
// receive irq, then handshakes with the ARM9 over the sync register.

#pragma thumb on

// Thumb veneers to OS_DisableInterrupts / OS_RestoreInterrupts and the IRQ setup calls.
extern u32 FUN_022c6f28(void);
extern void FUN_022c6f34(u32 state);
extern void FUN_022c7388(OSIrqMask mask);    /* veneer to OS_ResetRequestIrqMask */
extern void FUN_022c09ec(OSIrqMask mask, OSIrqFunction function);   /* veneer to OS_SetIrqFunction */
extern void FUN_022c09f8(OSIrqMask mask);    /* veneer to OS_EnableIrqMask */
extern void FUN_022c7394(u32 cycles);        /* veneer to OS_SpinWait */
extern void FUN_037fef00(void);              /* PXIi_HandlerRecvFifoNotEmpty (WRAM) */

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
