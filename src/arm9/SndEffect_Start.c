// decomp: module=unk_autoload_0 addr=0x0233016c name=SndEffect_Start
#include "include/snd_effect.h"

void SndEffect_OnCapture(void *bufL, void *bufR, u32 len, int format, void *arg);

BOOL SndEffect_Start(void *buffer, u32 bufSize, int type)
{
    SndEffect_SetType(type);
    return NNS_SndCaptureStartEffect(buffer, bufSize, NNS_SND_CAPTURE_FORMAT_PCM16, 32000, 2,
                                     SndEffect_OnCapture, &sSndEffect);
}
