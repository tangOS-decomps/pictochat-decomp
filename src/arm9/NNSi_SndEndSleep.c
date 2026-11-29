// decomp: module=unk_autoload_0 addr=0x0232e7fc name=NNSi_SndEndSleep
#include "include/nns_snd.h"

void FUN_0232f3d4(void);    // NNSi_SndCaptureEndSleep

// Post-sleep callback.
void NNSi_SndEndSleep(void *arg)
{
    FUN_0232f3d4();
}
