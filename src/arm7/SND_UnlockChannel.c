// decomp: module=arm7 addr=0x022c84f4 name=SND_UnlockChannel
// flags: -O4,s

#include "include/snd_exchannel_arm7.h"

#pragma thumb on

void SND_UnlockChannel(u32 chBitMask, u32 flags)
{
    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL)
        G_03805814.weakLockChannel &= ~chBitMask;
    else
        G_03805814.lockChannel &= ~chBitMask;
}
