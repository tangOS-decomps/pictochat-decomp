// decomp: module=arm7 addr=0x022c864c name=SndEx_StartChannel
#include "include/snd_exchannel_arm7.h"

// Starts the attack phase and the LFO from zero; the channel goes live on the
// next update.
void SndEx_StartChannel(SNDExChannel *chp, s32 length)
{
    chp->envDecay = -92544;
    chp->envStatus = SND_ENV_ATTACK;
    chp->length = length;
    chp->lfo.counter = 0;
    chp->lfo.delayCounter = 0;
    chp->startFlag = TRUE;
    chp->activeFlag = TRUE;
}
