#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetTrackPitch(int playerNo, u32 trackBitMask, int pitch)
{
    SNDi_SetTrackParam(playerNo, trackBitMask, 0xc, pitch, 2);
}
