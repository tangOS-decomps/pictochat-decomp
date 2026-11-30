#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetTrackPan(int playerNo, u32 trackBitMask, int pan)
{
    SNDi_SetTrackParam(playerNo, trackBitMask, 0x1a, pan, 1);
}
