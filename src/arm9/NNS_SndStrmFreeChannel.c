// decomp: module=unk_autoload_0 addr=0x0232eed8 name=NNS_SndStrmFreeChannel
#pragma thumb on
#include "include/nns_snd.h"
#include "include/nns_sndarc_strm.h"

void NNS_SndStrmFreeChannel(NNSSndStrm *stream)
{
    if (stream->chBitFlag != 0) {
        NNS_SndUnlockChannel(stream->chBitFlag);
        stream->chBitFlag = 0;
        stream->numChannels = 0;
    }
}
