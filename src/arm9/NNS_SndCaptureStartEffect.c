// decomp: module=unk_autoload_0 addr=0x0232efec name=NNS_SndCaptureStartEffect
#include "include/nns_snd.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/snd_effect.h"

BOOL NNS_SndCaptureStartEffect(void *buffer, u32 bufSize, int format, int sampleRate, int numBlocks,
                               NNSSndCaptureCallback callback, void *arg)
{
    NNS_SndCaptureStopEffect();

    if (sCaptureInfo.active)
        return FALSE;

    MIi_CpuClear32(0, buffer, bufSize);
    DC_FlushRange(buffer, bufSize);

    return NNSi_SndCaptureStart(NNS_SND_CAPTURE_TYPE_EFFECT, buffer, (u8 *)buffer + bufSize / 2,
                                bufSize / 2, format, 0, 0, 1, sampleRate, 127, 0, 127,
                                numBlocks, callback, arg);
}
