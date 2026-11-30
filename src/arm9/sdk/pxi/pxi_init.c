// flags: -O4,p
#include "include/nitro/pxi/fifo.h"

#pragma push
#pragma thumb on

void PXI_Init(void)
{
    PXI_InitFifo();
}
#pragma pop
