// decomp: module=unk_autoload_0 addr=0x0232f3d4 name=NNSi_SndCaptureEndSleep
#include "include/nns_snd.h"

void FUN_02337440(u32 value, void *dst, u32 size);    // MIi_CpuClear32

void NNSi_SndCaptureEndSleep(void)
{
    NNSiSndCaptureInfo *info = &sCaptureInfo;

    if (!info->active)
        return;

    // Restart capture from a clean buffer.
    info->blockIndex = 0;
    FUN_02337440(0, info->bufferL, info->bufSize);
    FUN_02337440(0, info->bufferR, info->bufSize);
    DC_FlushRange(info->bufferL, info->bufSize);
    DC_FlushRange(info->bufferR, info->bufSize);
    FUN_02337768(info->chBitMask, info->capBitMask,
                 info->alarmNo >= 0 ? 1 << info->alarmNo : 0, 0);
}
