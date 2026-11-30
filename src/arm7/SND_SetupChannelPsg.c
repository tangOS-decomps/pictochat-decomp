// decomp: module=arm7 addr=0x022c76b8 name=SND_SetupChannelPsg
// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"
#include "include/nitro/snd/snd.h"

#define REG_SOUND0CNT 0x04000400

void SND_SetupChannelPsg(int chNo, int duty, int volume, int shift, int timer, int pan)
{
    int off = chNo << 4;

    G_038052e0[chNo] = (unsigned char)pan;
    if (G_03804944 >= 0)
        pan = G_03804944;
    G_038052f0[chNo] = (unsigned char)volume;
    if (G_038052dc > 0 && ((1 << chNo) & 0xfff5))
        volume = SND_CalcSurroundDecay(volume, pan);
    *(volatile unsigned int *)(REG_SOUND0CNT + off) =
        (unsigned int)((3 << 29) | (duty << 24) | (pan << 16) | (shift << 8) | volume);
    *(volatile unsigned short *)(REG_SOUND0CNT + 8 + off) = (unsigned short)(0x10000 - timer);
}
