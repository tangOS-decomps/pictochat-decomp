// decomp: module=arm7 addr=0x022c8518 name=SND_GetLockedChannel
// flags: -O4,s

#include "include/snd_exchannel_arm7.h"

#pragma thumb on

u32 SND_GetLockedChannel(u32 flags)
{
    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL)
        return G_03805814.weakLockChannel;
    return G_03805814.lockChannel;
}
