// decomp: module=unk_autoload_0 addr=0x0232f8e8 name=NNSi_SndHeapFlushCommand
#include "include/nns_sndheap.h"
#include "include/nitro/snd/snd.h"

#define SND_COMMAND_BLOCK 1

// Makes sure the ARM7 has finished with everything queued so far, so memory a
// dispose callback released is no longer in use.
void NNSi_SndHeapFlushCommand(void)
{
    u32 tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(tag);
}
