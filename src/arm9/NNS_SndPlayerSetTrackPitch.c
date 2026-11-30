#pragma thumb on
#include "include/nns_snd.h"

void NNS_SndPlayerSetTrackPitch(NNSSndHandle *handle, u32 trackBitMask, int pitch)
{
    if (NNS_SndHandleIsValid(handle))
        SND_SetTrackPitch(handle->player->playerNo, trackBitMask, pitch);
}
