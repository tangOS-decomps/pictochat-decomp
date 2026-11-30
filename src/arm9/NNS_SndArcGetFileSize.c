#include "include/nns_sndarc.h"

u32 NNS_SndArcGetFileSize(u32 fileId)
{
    const NNSSndArcFat *fat = sCurrent->fat;

    if (fileId >= fat->count)
        return 0;

    return fat->files[fileId].size;
}
