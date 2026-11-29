// decomp: module=unk_autoload_0 addr=0x023382ac name=PXI_SetFifoRecvCallback
// Installs the receive callback for a tag and publishes it in this CPU's
// handle-checker mask so the other CPU can see it is ready.

#include "include/pxi_fifo.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/pxi/fifo.h"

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
