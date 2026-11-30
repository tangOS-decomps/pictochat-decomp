// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Interrupt entry for timer 1: OSi_IrqCallback(5), called through
// its WRAM run address.

void OSi_IrqTimer1(void)
{
    FUN_037fc048(5);
}
