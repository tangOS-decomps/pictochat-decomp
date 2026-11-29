// decomp: module=unk_autoload_0 addr=0x0232e7d4 name=NNSi_SndBeginSleep
#include "include/nns_snd.h"

void NNSi_SndCaptureBeginSleep(void);

// Pre-sleep callback: stop capture and every channel, then wait until the
// ARM7 has run the stop command.
void NNSi_SndBeginSleep(void *arg)
{
    u32 commandTag;

    NNSi_SndCaptureBeginSleep();
    FUN_02337784(0, 0, 0, 0);
    commandTag = FUN_02337cac();
    FUN_02337b54(SND_COMMAND_BLOCK);
    FUN_02337c68(commandTag);
}
