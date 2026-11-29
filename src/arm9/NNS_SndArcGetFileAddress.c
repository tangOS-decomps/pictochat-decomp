// decomp: module=unk_autoload_0 addr=0x0232f74c name=NNS_SndArcGetFileAddress
#include "include/nns_sndarc.h"

void *NNS_SndArcGetFileAddress(u32 fileId)
{
    const NNSSndArcFat *fat = sCurrent->fat;

    if (fileId >= fat->count)
        return NULL;

    return fat->files[fileId].mem;
}
