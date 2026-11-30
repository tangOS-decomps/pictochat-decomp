#include "include/snd_effect.h"


BOOL SndEffect_Start(void *buffer, u32 bufSize, int type)
{
    SndEffect_SetType(type);
    return NNS_SndCaptureStartEffect(buffer, bufSize, NNS_SND_CAPTURE_FORMAT_PCM16, 32000, 2,
                                     SndEffect_OnCapture, &sSndEffect);
}
