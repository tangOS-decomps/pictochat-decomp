// decomp: module=unk_autoload_0 addr=0x023390dc name=PM_Init
// One-time setup: clear the request lock and hook PXI tag 8 once the ARM7
// side is listening.

#include "include/pm.h"
#include "include/pxi_fifo.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PM_Init(void)
{
    if (G_023c3564.initialized) {
        return;
    }
    G_023c3564.initialized = TRUE;

    G_023c3564.lock = FALSE;
    G_023c3564.callback = NULL;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_PM, PXI_PROC_ARM7)) {
        SVC_WaitByLoop(100);
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_PM, (PXIFifoCallback)PMi_CommonCallback);

    G_023c3564.lcdOffCount = G_023c3564.lcdOnCount = HW_VBLANK_COUNT;
}
