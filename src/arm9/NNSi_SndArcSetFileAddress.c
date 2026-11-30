#include "include/nns_sndarc.h"

void NNSi_SndArcSetFileAddress(u32 fileId, void *address)
{
    sCurrent->fat->files[fileId].mem = address;
}
