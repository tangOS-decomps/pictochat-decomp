// decomp: module=arm7 addr=0x022c8454 name=SND_LockChannel
// flags: -O4,s
//
// Takes every channel in chBitMask away from the sequencer: each one not
// already locked is dropped (its callback told so), stopped and freed. Then
// the mask joins the weak lock set (flags bit 0) or the hard lock set.
//
// NOTE: verify with --size 0xa0, not 0x96 - the stated bound stops inside
// this function's own alignment padding + trailing pool.
#include "include/snd_exchannel_arm7.h"

#pragma thumb on

void SND_LockChannel(u32 chBitMask, u32 flags)
{
    SNDExChannel *chp;
    int i;
    u32 m;

    m = chBitMask;
    i = 0;
    while (i < SND_CHANNEL_NUM && m != 0) {
        if (m & 1) {
            chp = &SNDi_Work.channel[i];
            if (!(G_03805814.lockChannel & (1UL << i))) {
                if (chp->callback != NULL) {
                    chp->callback(chp, SND_EX_CHANNEL_CALLBACK_DROP, chp->callbackData);
                }
                SND_StopChannel(i, 0);
                chp->prio = 0;
                SND_FreeExChannel(chp);
                chp->syncFlag = 0;
                chp->activeFlag = 0;
            }
        }
        i++;
        m >>= 1;
    }

    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL) {
        G_03805814.weakLockChannel |= chBitMask;
    } else {
        G_03805814.lockChannel |= chBitMask;
    }
}
