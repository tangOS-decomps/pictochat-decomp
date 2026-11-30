// decomp: module=unk_autoload_0 addr=0x02339454 name=PMi_SendPxiData
// Pushes one word to the ARM7 on the PM tag, retrying while the FIFO is full.

#include "include/pm.h"
#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_SendPxiData(u32 data)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, data, FALSE) != PXI_FIFO_SUCCESS) {
    }
}
