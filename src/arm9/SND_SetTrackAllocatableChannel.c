#include "include/snd_command.h"

void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask)
{
    PushCommand_impl(9, playerNo, trackBitMask, chBitMask, 0);
}
