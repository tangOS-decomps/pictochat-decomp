// decomp: module=arm7 addr=0x022c4bac name=OSi_AllocateCartridgeBus
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

// Cartridge-lock hook; the ARM7 has nothing to switch.

void OSi_AllocateCartridgeBus(void)
{
}
