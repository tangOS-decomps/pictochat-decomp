// decomp: module=arm7 addr=0x022c46a4 name=OSi_IrqTimer2
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Interrupt entry for timer 2: OSi_IrqCallback(6), called through
// its WRAM run address.

void OSi_IrqTimer2(void)
{
    FUN_037fc048(6);
}
