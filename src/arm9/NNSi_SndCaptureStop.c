// decomp: module=unk_autoload_0 addr=0x0232f304 name=NNSi_SndCaptureStop
#include "include/nns_snd.h"
#include "include/nitro/os/message.h"
#include "include/nitro/snd/snd.h"

void NNSi_SndCaptureStop(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;
    BOOL hasAlarm;

    if (!info->active)
        return;

    hasAlarm = info->alarmNo >= 0;
    SND_StopTimer(info->chBitMask, info->capBitMask, hasAlarm ? 1 << info->alarmNo : 0, 0);

    if (hasAlarm) {
        u32 commandTag = SND_GetCurrentCommandTag();

        SND_FlushCommand(SND_COMMAND_BLOCK);
        SND_WaitForCommandProc(commandTag);
        // Drop callbacks still queued for the effect thread.
        while (OS_ReceiveMessage(&sCaptureMesgQ, NULL, 0)) {
        }
    }

    if (info->capBitMask != 0)
        NNSi_SndFreeCapture(info->capBitMask);
    if (info->lockChannel != 0)
        NNS_SndUnlockChannel(info->lockChannel);
    if (hasAlarm)
        NNSi_SndFreeAlarm(info->alarmNo);
    if (info->type == NNS_SND_CAPTURE_TYPE_EFFECT)
        SND_SetOutputSelector(0, 0, 0, 0);

    info->active = FALSE;
}
