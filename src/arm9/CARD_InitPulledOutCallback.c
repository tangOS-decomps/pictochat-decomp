// decomp: module=unk_autoload_0 addr=0x02332670 name=CARD_InitPulledOutCallback
#include "include/card_pullout.h"

void PXI_Init(void);                                                    // PXI_Init
void PXI_SetFifoRecvCallback(int tag, void (*callback)(u32 tag, u32 data, int err));  // PXI_SetFifoRecvCallback

void CARD_InitPulledOutCallback(void)
{
    PXI_Init();
    CARDi_PullOut.slotResetCount = 0;
    CARDi_PullOut.isPulledOut = FALSE;
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_PULLED_OUT, CARDi_PulledOutCallback);
    CARDi_PullOut.callback = NULL;
}
