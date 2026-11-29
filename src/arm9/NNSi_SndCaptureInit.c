// decomp: module=unk_autoload_0 addr=0x0232f06c name=NNSi_SndCaptureInit
#include "include/nns_snd.h"

void NNSi_SndCaptureInit(void)
{
    sCaptureThread.active = FALSE;
    sCaptureInfo.active = FALSE;
}
