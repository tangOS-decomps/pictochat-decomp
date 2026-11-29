// decomp: module=unk_autoload_0 addr=0x0232e7fc name=NNSi_SndEndSleep
#include "include/nns_snd.h"

void NNSi_SndCaptureEndSleep(void);

// Post-sleep callback.
void NNSi_SndEndSleep(void *arg)
{
    NNSi_SndCaptureEndSleep();
}
