// decomp: module=arm7 addr=0x022c7624 name=SND_SetupChannelPcm
// flags: -O4,s

// Programs a PCM channel: control word, timer, loop start/length and source.

#pragma thumb on

#include "include/snd_channel_arm7.h"

#define REG_SOUND0CNT 0x04000400

void SND_SetupChannelPcm(int chNo, const void *dataAddr, int format, int loop, int loopStart,
                  int loopLen, int volume, int shift, int timer, int pan)
{
    int off = chNo << 4;

    G_038052e0[chNo] = (unsigned char)pan;
    if (G_03804944 >= 0)
        pan = G_03804944;
    G_038052f0[chNo] = (unsigned char)volume;
    if (G_038052dc > 0 && ((1 << chNo) & 0xfff5))
        volume = SND_CalcSurroundDecay(volume, pan);
    *(volatile unsigned int *)(REG_SOUND0CNT + off) =
        (unsigned int)((format << 29) | (loop << 27) | (pan << 16) | (shift << 8) | volume);
    *(volatile unsigned short *)(REG_SOUND0CNT + 8 + off) = (unsigned short)(0x10000 - timer);
    *(volatile unsigned short *)(REG_SOUND0CNT + 0xa + off) = (unsigned short)loopStart;
    *(volatile unsigned int *)(REG_SOUND0CNT + 0xc + off) = (unsigned int)loopLen;
    *(volatile unsigned int *)(REG_SOUND0CNT + 4 + off) = (unsigned int)dataAddr;
}
