// decomp: module=unk_autoload_0 addr=0x0232e9d8 name=NNS_SndPlayerSetChannelPriority
#pragma thumb on
#include "include/nns_snd.h"

void NNS_SndPlayerSetChannelPriority(NNSSndHandle *handle, int prio)
{
    if (NNS_SndHandleIsValid(handle))
        SND_SetPlayerChannelPriority(handle->player->playerNo, prio);
}
