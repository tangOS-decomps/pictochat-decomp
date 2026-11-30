// flags: -O4,p
#include "include/pxi_fifo.h"
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/pxi/fifo.h"

#pragma push
// One-time FIFO setup: clears the callback table, enables the FIFO and its
// receive interrupt, then handshakes with the ARM7 over the sync register.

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
#pragma pop

#pragma push
// Installs the receive callback for a tag and publishes it in this CPU's
// handle-checker mask so the other CPU can see it is ready.

#pragma thumb on

void PXI_SetFifoRecvCallback(int fifotag, PXIFifoCallback callback)
{
    PXISystemWork *work = PXI_SYSTEM_WORK;
    u32 enabled;

    enabled = OS_DisableInterrupts();
    PXIi_FifoRecvCallbackTable[fifotag] = callback;
    if (callback != NULL) {
        work->pxiHandleChecker[PXI_PROC_ARM9] |= 1 << fifotag;
    } else {
        work->pxiHandleChecker[PXI_PROC_ARM9] &= ~(1 << fifotag);
    }
    OS_RestoreInterrupts(enabled);
}
#pragma pop

#pragma push
// TRUE once CPU `proc` has installed a receive callback for `fifotag`.

#pragma thumb on

BOOL PXI_IsCallbackReady(int fifotag, int proc)
{
    PXISystemWork *work = PXI_SYSTEM_WORK;
    BOOL ready = TRUE;

    if ((work->pxiHandleChecker[proc] & (1u << fifotag)) == 0) {
        ready = FALSE;
    }
    return ready;
}
#pragma pop

#pragma push
// Packs tag, error flag and 26 bits of data into one FIFO word and sends it.

#pragma thumb on

int PXI_SendWordByFifo(int fifotag, u32 data, BOOL err)
{
    PXIFifoMessage fifomsg;

    fifomsg.e.tag = fifotag;
    fifomsg.e.err = err;
    fifomsg.e.data = data;
    return PXIi_SetToFifo(fifomsg.raw);
}
#pragma pop

#pragma push
// FIFO receive interrupt: drains the FIFO, handing each word to its tag's
// callback. A word for a tag with no callback is bounced back with the error
// bit set so the sender knows nobody is listening.

#pragma thumb on

void PXIi_HandlerRecvFifoNotEmpty(void)
{
    PXIFifoMessage fifomsg;
    int result;
    int tag;

    while (TRUE) {
        result = PXIi_GetFromFifo(&fifomsg.raw);
        if (result == PXI_FIFO_FAIL_RECV_EMPTY) {
            break;
        }
        if (result == PXI_FIFO_FAIL_RECV_ERR) {
            continue;
        }

        tag = fifomsg.e.tag;
        if (tag == 0) {
            continue;
        }

        if (PXIi_FifoRecvCallbackTable[tag] != NULL) {
            PXIi_FifoRecvCallbackTable[tag](tag, fifomsg.e.data, fifomsg.e.err);
        } else if (!fifomsg.e.err) {
            fifomsg.e.err = TRUE;
            PXIi_SetToFifo(fifomsg.raw);
        }
    }
}
#pragma pop
