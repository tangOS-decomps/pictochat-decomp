// decomp: module=arm7 addr=0x022c46b4 name=OSi_IrqTimer3
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Interrupt entry for timer 3: OSi_IrqCallback(7), called through
// its WRAM run address.

void OSi_IrqTimer3(void)
{
    FUN_037fc048(7);
}
