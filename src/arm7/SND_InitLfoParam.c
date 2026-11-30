// decomp: module=arm7 addr=0x022c857c name=SND_InitLfoParam
#include "include/nitro/snd/snd.h"

void SND_InitLfoParam(SNDLfoParam *param)
{
    param->target = 0;
    param->depth = 0;
    param->range = 1;
    param->speed = 16;
    param->delay = 0;
}
