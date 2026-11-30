// flags: -O4,s
#include "include/snd_channel_arm7.h"
#include "include/nitro/snd/snd.h"
#include "include/nds/types.h"

#pragma push
// Programs a PCM channel: control word, timer, loop start/length and source.

#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on

void SND_SetupChannelNoise(int chNo, int volume, int shift, int timer, int pan)
{
    int off = chNo << 4;

    G_038052e0[chNo] = (unsigned char)pan;
    if (G_03804944 >= 0)
        pan = G_03804944;
    G_038052f0[chNo] = (unsigned char)volume;
    if (G_038052dc > 0 && ((1 << chNo) & 0xfff5))
        volume = SND_CalcSurroundDecay(volume, pan);
    *(volatile unsigned int *)(REG_SOUND0CNT + off) =
        (unsigned int)((3 << 29) | (pan << 16) | (shift << 8) | volume);
    *(volatile unsigned short *)(REG_SOUND0CNT + 8 + off) = (unsigned short)(0x10000 - timer);
}
#pragma pop

void SND_StopChannel(int index, u32 flags)
{
    volatile u32* reg = (volatile u32*)0x04000400;
    u32 value = reg[index * 4] & 0x7FFFFFFF;

    if ((flags & 1) != 0) {
        value |= 0x8000;
    }

    reg[index * 4] = value;
}

#pragma push
#pragma thumb on

void SND_SetChannelVolume(int chNo, int volume, int shift)
{
    G_038052f0[chNo] = (unsigned char)volume;
    if (G_038052dc > 0 && ((1 << chNo) & 0xfff5)) {
        int pan = REG_SOUNDxCNT_PAN(chNo);
        volume = SND_CalcSurroundDecay(volume, pan);
    }
    REG_SOUNDxCNT_VOLS(chNo) = (unsigned short)((shift << 8) | volume);
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SetChannelTimer(int chNo, int timer)
{
    REG_SOUNDxTMR(chNo) = (unsigned short)(0x10000 - timer);
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SetChannelPan(int chNo, int pan)
{
    G_038052e0[chNo] = (unsigned char)pan;
    if (G_03804944 >= 0)
        pan = G_03804944;
    REG_SOUNDxCNT_PAN(chNo) = (unsigned char)pan;
    if (G_038052dc > 0 && ((1 << chNo) & 0xfff5))
        REG_SOUNDxCNT_VOL(chNo) = (unsigned char)SND_CalcSurroundDecay(G_038052f0[chNo], pan);
}
#pragma pop

#pragma push
#pragma thumb on

int SND_IsChannelActive(int chNo)
{
    return (REG_SOUNDxCNT_E(chNo) & 0x80) ? 1 : 0;
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SetMasterPan(int pan)
{
    int i;

    G_03804944 = pan;
    if (pan >= 0) {
        for (i = 0; i < 16; i++)
            REG_SOUNDxCNT_PAN(i) = (unsigned char)pan;
    } else {
        for (i = 0; i < 16; i++)
            REG_SOUNDxCNT_PAN(i) = G_038052e0[i];
    }
}
#pragma pop

#pragma push
#pragma thumb on

unsigned int SND_GetChannelControl(int chNo)
{
    return REG_SOUNDxCNT(chNo);
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SetSurroundDecay(int decay)
{
    int i;

    G_038052dc = decay;
    for (i = 0; i < 16; i++) {
        if ((1 << i) & 0xfff5) {
            int pan = REG_SOUNDxCNT_PAN(i);
            REG_SOUNDxCNT_VOL(i) = (unsigned char)SND_CalcSurroundDecay(G_038052f0[i], pan);
        }
    }
}
#pragma pop

#pragma push
// Scales a volume down for channels panned hard left (pan < 24) or right (pan > 104)
// by the surround decay amount.

#pragma thumb on

int SND_CalcSurroundDecay(int vol, int pan)
{
    if (pan < 24)
        return vol * (((0x7fff - G_038052dc) << 6) + G_038052dc * (pan + 40)) >> 21;
    else if (pan <= 104)
        return vol;
    else
        return vol * (((G_038052dc + 0x7fff) << 6) + -G_038052dc * (pan - 40)) >> 21;
}
#pragma pop
