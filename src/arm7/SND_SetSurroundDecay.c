// decomp: module=arm7 addr=0x022c78f0 name=SND_SetSurroundDecay
// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"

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
