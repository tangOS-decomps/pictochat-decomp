// decomp: module=unk_autoload_0 addr=0x02338c74 name=TP_Init
// One-time setup: reset the request state and hook PXI tag 6 once the ARM7
// side is listening.

#include "include/tp.h"
#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

void TPi_TPCallback(int tag, u32 data, BOOL err);

void TP_Init(void)
{
    if (G_023c3528.initialized) {
        return;
    }
    G_023c3528.initialized = TRUE;

    PXI_Init();

    G_023c3528.index = 0;
    G_023c3528.callback = NULL;
    G_023c3528.samplingBufs = NULL;
    G_023c3528.state = TP_STATE_READY;
    G_023c3528.calibrate_flg = FALSE;
    G_023c3528.command_flg = 0;
    G_023c3528.err_flg = 0;

    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_TOUCHPANEL, PXI_PROC_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_TOUCHPANEL, (PXIFifoCallback)TPi_TPCallback);
}
