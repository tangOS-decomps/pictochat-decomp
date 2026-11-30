// decomp: module=unk_autoload_0 addr=0x0232ef28 name=NNS_SndStrmStop
#include "include/nns_snd.h"
#include "include/nns_sndarc_strm.h"

void NNS_SndStrmStop(NNSSndStrm *stream)
{
    if (stream->activeFlag)
        NNSi_SndStrmForceStop(stream);
}
