//cpp
// decomp: module=unk_autoload_0 addr=0x0232e94c name=NNS_SndPlayerStopSeq
#include "include/nns_snd.h"

extern "C" void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame)
{
    NNSi_SndStopSeq(handle->player, fadeFrame);
}
