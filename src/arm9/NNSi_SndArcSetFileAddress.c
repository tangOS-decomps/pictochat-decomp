// decomp: module=unk_autoload_0 addr=0x0232f76c name=NNSi_SndArcSetFileAddress
#include "include/nns_sndarc.h"

void NNSi_SndArcSetFileAddress(u32 fileId, void *address)
{
    sCurrent->fat->files[fileId].mem = address;
}
