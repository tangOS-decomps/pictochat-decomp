// decomp: module=unk_autoload_0 addr=0x0232f398 name=NNSi_SndCaptureBeginSleep
#include "include/nns_snd.h"
#include "include/nitro/snd/snd.h"

// Run from the sound pre-sleep callback: halt the capture timers and wait for
// the ARM7.
void NNSi_SndCaptureBeginSleep(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;
    u32 commandTag;

    if (!info->active)
        return;

    SND_StopTimer(info->chBitMask, info->capBitMask, info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(commandTag);
}
