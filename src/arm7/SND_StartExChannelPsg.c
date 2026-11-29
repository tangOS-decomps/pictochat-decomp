// decomp: module=arm7 addr=0x022c8178 name=SND_StartExChannelPsg
// flags: -O4,s
#include "include/snd_exchannel_arm7.h"

// Only channels 8..13 can play PSG square waves; the duty rides in the data
// pointer and the timer starts at the PSG base rate.

#pragma thumb on

BOOL SND_StartExChannelPsg(SNDExChannel *chp, int duty, s32 length)
{
    if (chp->myNo < 8) return FALSE;
    if (chp->myNo > 13) return FALSE;
    chp->type = SND_EX_CHANNEL_PSG;
    chp->data = (const void *)duty;
    chp->wave.timer = 8006;
    SndEx_StartChannel(chp, length);
    return TRUE;
}
