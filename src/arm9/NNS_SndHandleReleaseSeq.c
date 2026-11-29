// decomp: module=unk_autoload_0 addr=0x0232e988 name=NNS_SndHandleReleaseSeq
#include "include/nns_snd.h"

// The sequence keeps playing; the handle just stops tracking it.
void NNS_SndHandleReleaseSeq(NNSSndHandle *handle)
{
    if (NNS_SndHandleIsValid(handle)) {
        handle->player->handle = NULL;
        handle->player = NULL;
    }
}
