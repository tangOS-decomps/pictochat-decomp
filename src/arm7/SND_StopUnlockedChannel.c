// decomp: module=arm7 addr=0x022c83dc name=SND_StopUnlockedChannel
// flags: -O4,s
// THUMB (the nominal size 0x70 is a multiple of 4, but this really is Thumb).
// NOTE: verify with --size 0x78, not the nominal 0x70 - the stated size
// excludes this function's own trailing 2-word literal pool.
#include "include/snd_exchannel_arm7.h"

#pragma thumb on

// Stops and frees every channel in chBitMask that is not hard-locked, telling
// its owner through the callback first. The ROM clears syncFlag and
// activeFlag as two separate read-modify-writes.
void SND_StopUnlockedChannel(u32 chBitMask, u32 flags)
{
    SNDExChannel *chp;
    int i;

    for (i = 0; i < SND_CHANNEL_NUM && chBitMask != 0; i++, chBitMask >>= 1) {
        if (chBitMask & 1) {
            chp = &SNDi_Work.channel[i];

            if (!(G_03805814.lockChannel & (1u << i))) {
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
    }
}
