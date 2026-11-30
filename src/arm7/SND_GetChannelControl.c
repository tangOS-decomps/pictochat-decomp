// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"

unsigned int SND_GetChannelControl(int chNo)
{
    return REG_SOUNDxCNT(chNo);
}
