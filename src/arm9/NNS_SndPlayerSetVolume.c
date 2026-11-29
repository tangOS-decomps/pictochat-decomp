// decomp: module=unk_autoload_0 addr=0x0232e9a8 name=NNS_SndPlayerSetVolume
#include "include/nns_snd.h"

void NNS_SndPlayerSetVolume(NNSSndHandle *handle, int volume)
{
    if (NNS_SndHandleIsValid(handle))
        handle->player->volume = volume;
}
