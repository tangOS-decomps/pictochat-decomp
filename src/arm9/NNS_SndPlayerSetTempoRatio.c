// decomp: module=unk_autoload_0 addr=0x0232e9d8 name=NNS_SndPlayerSetTempoRatio
#pragma thumb on
#include "include/nns_snd.h"

void NNS_SndPlayerSetTempoRatio(NNSSndHandle *handle, int ratio)
{
    if (NNS_SndHandleIsValid(handle))
        FUN_02337720(handle->player->playerNo, ratio);
}
