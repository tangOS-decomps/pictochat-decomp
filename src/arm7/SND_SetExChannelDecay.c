#include "include/snd_exchannel_arm7.h"

void SND_SetExChannelDecay(SNDExChannel *chp, int decay)
{
    chp->decay = SndEx_CalcDecayCoeff(decay);
}
