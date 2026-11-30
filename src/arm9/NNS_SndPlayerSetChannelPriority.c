#pragma thumb on
#include "include/nns_snd.h"

void NNS_SndPlayerSetChannelPriority(NNSSndHandle *handle, int prio)
{
    if (NNS_SndHandleIsValid(handle))
        SND_SetPlayerChannelPriority(handle->player->playerNo, prio);
}
