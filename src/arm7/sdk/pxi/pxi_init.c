// flags: -O4,s
#include "include/nitro/pxi/fifo.h"
#include "include/os_wram_arm7.h"

#pragma push
#pragma thumb on

void PXI_Init(void)
{
    FUN_037fed80();
}
#pragma pop
