// decomp: module=unk_autoload_0 addr=0x02332670 name=CARD_InitPulledOutCallback
#include "include/card_pullout.h"

void FUN_023381f8(void);                                                    // PXI_Init
void FUN_023382ac(int tag, void (*callback)(u32 tag, u32 data, int err));  // PXI_SetFifoRecvCallback

void CARD_InitPulledOutCallback(void)
{
    FUN_023381f8();
    CARDi_PullOut.slotResetCount = 0;
    CARDi_PullOut.isPulledOut = FALSE;
    FUN_023382ac(PXI_FIFO_TAG_PULLED_OUT, CARDi_PulledOutCallback);
    CARDi_PullOut.callback = NULL;
}
