#include "include/snd_exchannel_arm7.h"

#pragma thumb on

BOOL SND_StartExChannelPcm(SNDExChannel *chp, const SNDWaveParam *wave, const void *data,
                           s32 length)
{
    chp->type = SND_EX_CHANNEL_PCM;
    chp->wave = *wave;
    chp->data = data;
    SndEx_StartChannel(chp, length);
    return TRUE;
}
