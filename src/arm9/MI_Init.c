// decomp: module=unk_autoload_0 addr=0x023376bc name=MI_Init
// Gives all shared WRAM to the ARM7 and stops DMA channel 0.
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/mi/wram.h"

#pragma thumb on
void MI_Init(void) { MI_SetWramBank(3); MI_StopDma(0); }
