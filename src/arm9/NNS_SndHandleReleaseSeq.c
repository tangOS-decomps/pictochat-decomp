#include "include/nns_snd.h"

// The sequence keeps playing; the handle just stops tracking it.
void NNS_SndHandleReleaseSeq(NNSSndHandle *handle)
{
    if (NNS_SndHandleIsValid(handle)) {
        handle->player->handle = NULL;
        handle->player = NULL;
    }
}
