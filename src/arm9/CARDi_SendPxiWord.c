// decomp: module=unk_autoload_0 addr=0x0233273c name=CARDi_SendPxiWord
#include "include/nds/types.h"

#define PXI_FIFO_TAG_CARD 14

int FUN_0233831c(int fifoTag, u32 data, int err);     // PXI_SendWordByFifo, nonzero on failure
void SVC_WaitByLoop(s32 count);

// Sends one word to the ARM7's card handler, retrying until the FIFO takes it.
void CARDi_SendPxiWord(u32 data, s32 retryWait)
{
    while (FUN_0233831c(PXI_FIFO_TAG_CARD, data, 0) != 0)
        SVC_WaitByLoop(retryWait);
}
