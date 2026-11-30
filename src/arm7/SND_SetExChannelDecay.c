// decomp: module=arm7 addr=0x022c8254 name=SND_SetExChannelDecay
#include "include/snd_exchannel_arm7.h"

void SND_SetExChannelDecay(SNDExChannel *chp, int decay)
{
    chp->decay = SndEx_CalcDecayCoeff(decay);
}
