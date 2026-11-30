// decomp: module=unk_autoload_0 addr=0x023364f0 name=G2_GetBG2ScrPtr
// flags: -noThumb
#include "include/nds/types.h"
#include "include/nitro/gx/g2.h"

void *G2_GetBG2ScrPtr(void)
{
    u32 bgMode = REG32(0x04000000) & 7;
    u32 cnt = REG16(0x0400000C);
    u32 offset = ((REG32(0x04000000) & 0x38000000) >> 27) * 0x10000;
    u32 base = (cnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x06000000 + offset + base * 0x800);
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06000000 + base * 0x4000);
        } else {
            return (void *)(0x06000000 + offset + base * 0x800);
        }
    case 6:
        return (void *)0x06000000;
    default:
        return 0;
    }
}
