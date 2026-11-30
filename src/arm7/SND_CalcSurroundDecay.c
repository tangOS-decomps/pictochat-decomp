// decomp: module=arm7 addr=0x022c7938 name=SND_CalcSurroundDecay
// flags: -O4,s

// Scales a volume down for channels panned hard left (pan < 24) or right (pan > 104)
// by the surround decay amount.

#pragma thumb on

#include "include/snd_channel_arm7.h"

int SND_CalcSurroundDecay(int vol, int pan)
{
    if (pan < 24)
        return vol * (((0x7fff - G_038052dc) << 6) + G_038052dc * (pan + 40)) >> 21;
    else if (pan <= 104)
        return vol;
    else
        return vol * (((G_038052dc + 0x7fff) << 6) + -G_038052dc * (pan - 40)) >> 21;
}
