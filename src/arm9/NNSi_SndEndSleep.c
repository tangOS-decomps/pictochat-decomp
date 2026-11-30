#include "include/nns_snd.h"

// Post-sleep callback.
void NNSi_SndEndSleep(void *arg)
{
    NNSi_SndCaptureEndSleep();
}
