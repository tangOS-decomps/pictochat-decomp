// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

void OS_SpinWait(int cycles)
{
    FUN_037fb7b8(cycles / 4);
}
