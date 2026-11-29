// decomp: module=unk_autoload_0 addr=0x0233273c name=CARDi_SendPxiWord
#include "include/nds/types.h"
#include "include/nitro/card/card.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/pxi/fifo.h"

#define PXI_FIFO_TAG_CARD 14

// Sends one word to the ARM7's card handler, retrying until the FIFO takes it.
void CARDi_SendPxiWord(u32 data, s32 retryWait)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CARD, data, 0) != 0)
        SVC_WaitByLoop(retryWait);
}
