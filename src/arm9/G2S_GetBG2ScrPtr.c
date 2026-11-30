// decomp: module=unk_autoload_0 addr=0x02336574 name=G2S_GetBG2ScrPtr
#pragma thumb on
#include "include/nds/types.h"
#include "include/nitro/gx/g2.h"

void *G2S_GetBG2ScrPtr(void)
{
    u32 bgMode = REG32(0x04001000) & 7;
    u32 cnt = REG16(0x0400100C);
    u32 base = (cnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x06200000 + base * 0x800);
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06200000 + base * 0x4000);
        } else {
            return (void *)(0x06200000 + base * 0x800);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}
