// decomp: module=unk_autoload_0 addr=0x0232fc54 name=NNSi_SndArcWaveArcTableDisposeCallback
#include "include/nns_sndarc.h"

void NNSi_SndArcWaveArcTableDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    NNSi_SndArcDisposeFileAddress(mem, (NNSSndArc *)data1, data2);
    SND_DestroyWaveArc(mem);
}
