// decomp: module=unk_autoload_0 addr=0x0232ea00 name=NNS_SndPlayerSetTrackPan
#pragma thumb on
#include "include/nns_snd.h"

void NNS_SndPlayerSetTrackPan(NNSSndHandle *handle, u32 trackBitMask, int pan)
{
    if (NNS_SndHandleIsValid(handle))
        SND_SetTrackPan(handle->player->playerNo, trackBitMask, pan);
}
