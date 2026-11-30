// decomp: module=arm7 addr=0x022c6da4 name=OS_SpinWait
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

void OS_SpinWait(int cycles)
{
    FUN_037fb7b8(cycles / 4);
}
