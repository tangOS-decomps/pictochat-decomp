// decomp: module=arm7 addr=0x022c7cfc name=SND_ExChannelInit
// flags: -O4,s

#pragma thumb on

#include "include/snd_exchannel_arm7.h"
#include "include/nitro/snd/snd.h"

extern SNDExChannel G_0380583c[16];
extern unsigned int G_03805814[2];

void SND_ExChannelInit(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        SNDExChannel *chp = &G_0380583c[i];
        chp->myNo = (unsigned char)i;
        chp->syncFlag = 0;
        chp->activeFlag = 0;
    }
    G_03805814[1] = 0;
    G_03805814[0] = 0;
}
