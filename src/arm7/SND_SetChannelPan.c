// decomp: module=arm7 addr=0x022c7830 name=SND_SetChannelPan
// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"
#include "include/nitro/snd/snd.h"

void SND_SetChannelPan(int chNo, int pan)
{
    G_038052e0[chNo] = (unsigned char)pan;
    if (G_03804944 >= 0)
        pan = G_03804944;
    REG_SOUNDxCNT_PAN(chNo) = (unsigned char)pan;
    if (G_038052dc > 0 && ((1 << chNo) & 0xfff5))
        REG_SOUNDxCNT_VOL(chNo) = (unsigned char)SND_CalcSurroundDecay(G_038052f0[chNo], pan);
}
