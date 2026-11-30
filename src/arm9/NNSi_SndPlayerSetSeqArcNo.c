#include "include/nns_snd.h"

void NNSi_SndPlayerSetSeqArcNo(NNSSndHandle *handle, int seqArcNo, int index)
{
    if (!NNS_SndHandleIsValid(handle))
        return;
    handle->player->unk_34 = 2;
    handle->player->unk_38 = seqArcNo;
    handle->player->unk_3a = index;
}
