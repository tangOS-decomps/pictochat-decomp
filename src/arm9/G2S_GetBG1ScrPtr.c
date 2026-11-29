// decomp: module=unk_autoload_0 addr=0x023364d4 name=G2S_GetBG1ScrPtr
#include "include/nitro/gx/g2.h"

// Sub-engine BG1 screen base: G2S_GetBG0ScrPtr against DB_BG1CNT.

#pragma thumb on
void *G2S_GetBG1ScrPtr(void)
{
    return (void *)(((*(volatile unsigned short *)0x0400100a & 0x1f00) >> 8) * 0x800 + 0x06200000);
}
