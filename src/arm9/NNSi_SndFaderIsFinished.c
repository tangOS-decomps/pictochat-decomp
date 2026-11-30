#include "include/nns_snd.h"

BOOL NNSi_SndFaderIsFinished(const NNSSndFader *fader)
{
    if (fader->counter >= fader->frame)
        return TRUE;
    return FALSE;
}
