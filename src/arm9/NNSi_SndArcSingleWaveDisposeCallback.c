// decomp: module=unk_autoload_0 addr=0x0232fc68 name=NNSi_SndArcSingleWaveDisposeCallback
#include "include/nns_sndarc.h"

// data1 is the wave archive and data2 the wave index the block was loaded for.
void NNSi_SndArcSingleWaveDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    if (mem == FUN_023381cc((SNDWaveArc *)data1, data2))
        FUN_023381ac((SNDWaveArc *)data1, data2, NULL);

    FUN_023378ac(mem, (u8 *)mem + size);
}
