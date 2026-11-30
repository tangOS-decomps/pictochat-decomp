// decomp: module=arm7 addr=0x022c4664 name=OSi_IrqDma2
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Interrupt entry for DMA channel 2: OSi_IrqCallback(2), called through its
// WRAM run address.

void OSi_IrqDma2(void)
{
    FUN_037fc048(2);
}
