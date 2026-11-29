// decomp: module=arm7 addr=0x022c857c name=SND_InitLfoParam
#include "include/nitro/snd/snd.h"

void SND_InitLfoParam(unsigned char *object)
{
    object[0] = 0;
    object[2] = 0;
    object[3] = 1;
    object[1] = 0x10;
    *(unsigned short *)(object + 4) = 0;
}
