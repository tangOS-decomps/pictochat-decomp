// decomp: module=unk_autoload_0 addr=0x0232f3d4 name=NNSi_SndCaptureEndSleep
#include "include/nns_snd.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"

void NNSi_SndCaptureEndSleep(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;

    if (!info->active)
        return;

    // Restart capture from a clean buffer.
    info->blockIndex = 0;
    MIi_CpuClear32(0, info->bufferL, info->bufSize);
    MIi_CpuClear32(0, info->bufferR, info->bufSize);
    DC_FlushRange(info->bufferL, info->bufSize);
    DC_FlushRange(info->bufferR, info->bufSize);
    SND_StartTimer(info->chBitMask, info->capBitMask,
                 info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
}
