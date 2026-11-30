// decomp: module=arm7 addr=0x022c4674 name=OSi_IrqDma3
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Interrupt entry for DMA channel 3: OSi_IrqCallback(3), called through its
// WRAM run address.

void OSi_IrqDma3(void)
{
    FUN_037fc048(3);
}
