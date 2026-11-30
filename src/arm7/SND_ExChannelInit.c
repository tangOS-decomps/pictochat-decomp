// decomp: module=arm7 addr=0x022c7cfc name=SND_ExChannelInit
// flags: -O4,s

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

void SND_ExChannelInit(void)
{
    int i;

    for (i = 0; i < SND_CHANNEL_NUM; i++) {
        SNDExChannel *chp = &SNDi_Work.channel[i];
        chp->myNo = (u8)i;
        chp->syncFlag = 0;
        chp->activeFlag = 0;
    }
    G_03805814.lockChannel = 0;
    G_03805814.weakLockChannel = 0;
}
