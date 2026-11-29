// decomp: module=arm7 addr=0x022c72e8 name=PXI_Init
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

#pragma thumb on

extern void FUN_037fed80(void);  /* PXI_InitFifo (WRAM) */

void PXI_Init(void)
{
    FUN_037fed80();
}
