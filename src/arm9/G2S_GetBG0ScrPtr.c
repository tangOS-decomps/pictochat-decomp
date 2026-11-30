// decomp: module=unk_autoload_0 addr=0x0233648c name=G2S_GetBG0ScrPtr
#include "include/nitro/gx/g2.h"

// Sub-engine BG0 screen base: the screen-base field
// of DB_BG0CNT scaled onto the sub BG VRAM base 0x06200000.

#pragma thumb on
void *G2S_GetBG0ScrPtr(void)
{
    return (void *)(((*(volatile unsigned short *)0x04001008 & 0x1f00) >> 8) * 0x800 + 0x06200000);
}
