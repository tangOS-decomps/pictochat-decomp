// decomp: module=unk_autoload_0 addr=0x0232fc68 name=NNSi_SndArcSingleWaveDisposeCallback
#include "include/nns_sndarc.h"
#include "include/nitro/snd/snd.h"

// data1 is the wave archive and data2 the wave index the block was loaded for.
void NNSi_SndArcSingleWaveDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    if (mem == SND_GetWaveDataAddress((SNDWaveArc *)data1, data2))
        SND_SetWaveDataAddress((SNDWaveArc *)data1, data2, NULL);

    SND_InvalidateWave(mem, (u8 *)mem + size);
}
