// decomp: module=unk_autoload_0 addr=0x02338200 name=PXI_InitFifo
// One-time FIFO setup: clears the callback table, enables the FIFO and its
// receive interrupt, then handshakes with the ARM7 over the sync register.

#include "include/pxi_fifo.h"
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/pxi/fifo.h"

#pragma thumb on

void PXI_InitFifo(void)
{
    u32 enabled;
    PXISystemWork *work = PXI_SYSTEM_WORK;
    int i;

    enabled = OS_DisableInterrupts();

    if (PXIi_FifoCtrlInit == 0) {
        PXIi_FifoCtrlInit = 1;
        work->pxiHandleChecker[PXI_PROC_ARM9] = 0;

        for (i = 0; i < PXI_MAX_FIFO_TAG; i++) {
            PXIi_FifoRecvCallbackTable[i] = NULL;
        }

        REG_PXI_FIFO_CNT = PXI_FIFO_CNT_SEND_CL | PXI_FIFO_CNT_RECV_RI | PXI_FIFO_CNT_E | PXI_FIFO_CNT_ERR;

        OS_ResetRequestIrqMask(OS_IE_FIFO_RECV);
        OS_SetIrqFunction(OS_IE_FIFO_RECV, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(OS_IE_FIFO_RECV);

        {
            int timeout;
            int sync;

            for (i = 0;; i++) {
                sync = REG_PXI_SUBPINTF & 0xf;
                REG_PXI_SUBPINTF = (u16)(sync << 8);

                if (sync == 0 && i > 4) {
                    break;
                }

                for (timeout = 1000; (REG_PXI_SUBPINTF & 0xf) == sync; timeout--) {
                    if (timeout <= 0) {
                        i = 0;
                        break;
                    }
                }
            }
        }
    }

    OS_RestoreInterrupts(enabled);
}

