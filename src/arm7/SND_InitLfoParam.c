#include "include/nitro/snd/snd.h"

void SND_InitLfoParam(SNDLfoParam *param)
{
    param->target = 0;
    param->depth = 0;
    param->range = 1;
    param->speed = 16;
    param->delay = 0;
}
