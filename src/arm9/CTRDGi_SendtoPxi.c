// decomp: module=unk_autoload_0 addr=0x02332934 name=CTRDGi_SendtoPxi
#include "include/nds/types.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/pxi/fifo.h"

#define PXI_FIFO_TAG_CTRDG 13

// Sends one word to the ARM7's Game Pak handler, retrying until the FIFO takes it.
void CTRDGi_SendtoPxi(u32 data)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CTRDG, data, 0) != 0)
        SVC_WaitByLoop(1);
}
