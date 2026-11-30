#include "include/nns_snd.h"

// Ramps the volume to targetVolume over frames (ignored while fading out).
void NNS_SndPlayerMoveVolume(NNSSndHandle *handle, int targetVolume, int frames)
{
    if (!NNS_SndHandleIsValid(handle))
        return;
    if (handle->player->status == NNS_SND_SEQ_PLAYER_STATUS_FADEOUT)
        return;
    NNSi_SndFaderSet(&handle->player->fader, targetVolume << 8, frames);
}
