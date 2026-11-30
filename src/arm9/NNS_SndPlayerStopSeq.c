#include "include/nns_snd.h"

void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame)
{
    NNSi_SndStopSeq(handle->player, fadeFrame);
}
