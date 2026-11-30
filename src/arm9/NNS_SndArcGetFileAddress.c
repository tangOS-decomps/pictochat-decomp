#include "include/nns_sndarc.h"

void *NNS_SndArcGetFileAddress(u32 fileId)
{
    const NNSSndArcFat *fat = sCurrent->fat;

    if (fileId >= fat->count)
        return NULL;

    return fat->files[fileId].mem;
}
