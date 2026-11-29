// decomp: module=arm7 addr=0x022c61e4 name=OS_IsTickAvailable
// flags: -O4,s -noThumb
#include "include/nitro/os/tick.h"

extern unsigned short G_038051f0;

int OS_IsTickAvailable(void)
{
    return G_038051f0;
}
