// decomp: module=arm7 addr=0x022c826c name=SND_SetExChannelRelease
#include "include/snd_exchannel_arm7.h"

#pragma thumb on

void SND_SetExChannelRelease(SNDExChannel *chp, int release)
{
    chp->release = SndEx_CalcDecayCoeff(release);
}
