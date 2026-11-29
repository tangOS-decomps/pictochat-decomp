// decomp: module=unk_autoload_0 addr=0x0232f050 name=NNS_SndCaptureStopEffect
#include "include/nns_snd.h"

void NNS_SndCaptureStopEffect(void)
{
    if (sCaptureInfo.active && sCaptureInfo.type == NNS_SND_CAPTURE_TYPE_EFFECT)
        NNSi_SndCaptureStop();
}
