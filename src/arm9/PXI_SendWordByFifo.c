// decomp: module=unk_autoload_0 addr=0x0233831c name=PXI_SendWordByFifo
// Packs tag, error flag and 26 bits of data into one FIFO word and sends it.

#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"

#pragma thumb on

int PXI_SendWordByFifo(int fifotag, u32 data, BOOL err)
{
    PXIFifoMessage fifomsg;

    fifomsg.e.tag = fifotag;
    fifomsg.e.err = err;
    fifomsg.e.data = data;
    return PXIi_SetToFifo(fifomsg.raw);
}

