// flags: -O4,s -noThumb
#include "include/nds/types.h"

extern unsigned char *G_0380fff4;

u32 WlRx_WrapAddr(u32 value)
{
    if (value >= 0x04805f60) {
        value -= *(u16 *)(G_0380fff4 + 0x3de);
    }
    return value;
}
