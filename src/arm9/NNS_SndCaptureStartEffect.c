// decomp: module=unk_autoload_0 addr=0x0232efec name=NNS_SndCaptureStartEffect
#include "include/nns_snd.h"

typedef void (*NNSSndCaptureEffectCallback)(void *bufL, void *bufR, u32 len, int format, void *arg);

BOOL NNS_SndCaptureStartEffect(void *buffer, u32 bufSize, int format, int sampleRate, int interval,
                  NNSSndCaptureEffectCallback callback, void *arg)
{
    NNS_SndCaptureStopEffect();

    if (sCaptureInfo.active)
        return FALSE;

    FUN_02337440(0, buffer, bufSize);
    FUN_02331504(buffer, bufSize);

    return FUN_0232f0d0(NNS_SND_CAPTURE_TYPE_EFFECT, buffer, (u8 *)buffer + bufSize / 2,
                        bufSize / 2, format, 0, 0, 1, sampleRate, 127, 0, 127,
                        interval, callback, arg);
}
