#include "include/nns_sndheap.h"

void NNSi_SndHeapInitSection(NNSSndHeapSection *section)
{
    NNS_FndInitList(&section->blockList, offsetof(NNSSndHeapBlock, link));
}
