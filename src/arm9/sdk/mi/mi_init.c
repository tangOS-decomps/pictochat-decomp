// flags: -O4,p
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/mi/wram.h"

#pragma push
// Gives all shared WRAM to the ARM7 and stops DMA channel 0.

#pragma thumb on
void MI_Init(void) { MI_SetWramBank(3); MI_StopDma(0); }
#pragma pop
