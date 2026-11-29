// decomp: module=unk_autoload_0 addr=0x0232fc14 name=NNSi_SndArcBankDisposeCallback
#include "include/nns_sndarc.h"

void NNSi_SndArcBankDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    NNSi_SndArcDisposeFileAddress(mem, (NNSSndArc *)data1, data2);
    SND_InvalidateBank(mem, (u8 *)mem + size);
    SND_DestroyBank(mem);
}
