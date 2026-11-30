// decomp: module=arm7 addr=0x022c7ab4 name=SND_SinIdx
// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma thumb on

extern const signed char G_038043bc[];

signed char SND_SinIdx(int index)
{
    if (index < 0x20)
        return G_038043bc[index];
    if (index < 0x40)
        return G_038043bc[0x40 - index];
    if (index < 0x60)
        return (signed char)-G_038043bc[index - 0x40];
    return (signed char)-G_038043bc[0x20 - (index - 0x60)];
}
