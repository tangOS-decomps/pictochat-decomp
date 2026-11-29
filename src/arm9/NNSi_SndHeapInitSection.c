// decomp: module=unk_autoload_0 addr=0x0232f890 name=NNSi_SndHeapInitSection
#include "include/nns_sndheap.h"

void NNSi_SndHeapInitSection(NNSSndHeapSection *section)
{
    NNS_FndInitList(&section->blockList, offsetof(NNSSndHeapBlock, link));
}
