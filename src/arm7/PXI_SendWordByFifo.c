// decomp: module=arm7 addr=0x022c73f0 name=PXI_SendWordByFifo
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

#pragma thumb on

int PXI_SendWordByFifo(PXIFifoTag fifotag, u32 data, BOOL err)
{
    PXIFifoMessage msg;

    msg.e.tag = fifotag;
    msg.e.err = err;
    msg.e.data = data;
    return PXIi_SetToFifo(msg.raw);
}
