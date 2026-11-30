#include "include/nns_snd.h"

void NNS_SndPlayerSetVolume(NNSSndHandle *handle, int volume)
{
    if (NNS_SndHandleIsValid(handle))
        handle->player->volume = volume;
}
