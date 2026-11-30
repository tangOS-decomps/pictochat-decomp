// decomp: module=arm7 addr=0x022c81a8 name=SND_StartExChannelNoise
// flags: -O4,s
#include "include/snd_exchannel_arm7.h"

// Same shape as SND_StartExChannelPsg for the two noise channels, 14 and 15.

#pragma thumb on

BOOL SND_StartExChannelNoise(SNDExChannel *chp, s32 length)
{
    if (chp->myNo < 14) return FALSE;
    if (chp->myNo > 15) return FALSE;
    chp->type = SND_EX_CHANNEL_NOISE;
    chp->wave.timer = 8006;
    SndEx_StartChannel(chp, length);
    return TRUE;
}
