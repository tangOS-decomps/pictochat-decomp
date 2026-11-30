#include "include/nns_snd.h"
#include "include/nitro/snd/snd.h"

// Pre-sleep callback: stop capture and every channel, then wait until the
// ARM7 has run the stop command.
void NNSi_SndBeginSleep(void *arg)
{
    u32 commandTag;

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(commandTag);
}
