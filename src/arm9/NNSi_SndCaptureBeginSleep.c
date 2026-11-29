// decomp: module=unk_autoload_0 addr=0x0232f398 name=NNSi_SndCaptureBeginSleep
#include "include/nns_snd.h"

// Pre-sleep callback: halt the capture timers and wait for the ARM7.
void NNSi_SndCaptureBeginSleep(void *arg)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;
    u32 commandTag;

    if (!info->active)
        return;

    FUN_02337784(info->chBitMask, info->capBitMask, info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
    commandTag = FUN_02337cac();
    FUN_02337b54(SND_COMMAND_BLOCK);
    FUN_02337c68(commandTag);
}
