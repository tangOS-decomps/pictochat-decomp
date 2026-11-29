// decomp: module=unk_autoload_0 addr=0x0232f8e8 name=NNSi_SndHeapFlushCommand
#include "include/nns_sndheap.h"

#define SND_COMMAND_BLOCK 1

// Makes sure the ARM7 has finished with everything queued so far, so memory a
// dispose callback released is no longer in use.
void NNSi_SndHeapFlushCommand(void)
{
    u32 tag = FUN_02337cac();
    FUN_02337b54(SND_COMMAND_BLOCK);
    FUN_02337c68(tag);
}
