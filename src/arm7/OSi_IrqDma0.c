// decomp: module=arm7 addr=0x022c4644 name=OSi_IrqDma0
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Interrupt entry for DMA channel 0: OSi_IrqCallback(0), called through its
// WRAM run address.

void OSi_IrqDma0(void)
{
    FUN_037fc048(0);
}
