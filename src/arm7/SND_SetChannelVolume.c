// decomp: module=arm7 addr=0x022c77c8 name=SND_SetChannelVolume
// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"
#include "include/nitro/snd/snd.h"

void SND_SetChannelVolume(int chNo, int volume, int shift)
{
    G_038052f0[chNo] = (unsigned char)volume;
    if (G_038052dc > 0 && ((1 << chNo) & 0xfff5)) {
        int pan = REG_SOUNDxCNT_PAN(chNo);
        volume = SND_CalcSurroundDecay(volume, pan);
    }
    REG_SOUNDxCNT_VOLS(chNo) = (unsigned short)((shift << 8) | volume);
}
