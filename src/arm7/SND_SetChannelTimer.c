// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"
#include "include/nitro/snd/snd.h"

void SND_SetChannelTimer(int chNo, int timer)
{
    REG_SOUNDxTMR(chNo) = (unsigned short)(0x10000 - timer);
}
