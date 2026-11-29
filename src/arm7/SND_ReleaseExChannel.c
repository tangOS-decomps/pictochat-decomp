// decomp: module=arm7 addr=0x022c8280 name=SND_ReleaseExChannel
#include "include/nitro/snd/snd.h"

void SND_ReleaseExChannel(char *p)
{
    p[2] = 3;
}

