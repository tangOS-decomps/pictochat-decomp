// decomp: module=arm7 addr=0x022c4bb0 name=OSi_FreeCartridgeBus
// flags: -O4,s -noThumb
#include "include/nitro/os/spinlock.h"

// Cartridge-unlock hook; the ARM7 has nothing to switch.

void OSi_FreeCartridgeBus(void)
{
}
