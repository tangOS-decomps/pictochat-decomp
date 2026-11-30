// decomp: module=arm7 addr=0x022c6edc name=OS_HaltForever
// flags: -O4,s -noThumb

// Parks the ARM7 for good. The power manager jumps here after cutting power.


#include "include/os_wram_arm7.h"

void OS_HaltForever(void)
{
    while (1)
        FUN_022c5540();
}
