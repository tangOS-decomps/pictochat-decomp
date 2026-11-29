// decomp: module=arm7 addr=0x022c85d0 name=SND_GetLfoValue
// flags: -O4,s

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

extern signed char SND_SinIdx(int index);

int SND_GetLfoValue(SNDLfo *lfo)
{
    if (lfo->param.depth == 0)
        return 0;
    if (lfo->delayCounter < lfo->param.delay)
        return 0;
    return SND_SinIdx((unsigned int)lfo->counter >> 8) * lfo->param.depth * lfo->param.range;
}
