// decomp: module=arm7 addr=0x022c78a0 name=SND_SetMasterPan
// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"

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
