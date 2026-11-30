#include "include/nns_snd.h"

void NNSi_SndFaderUpdate(NNSSndFader *fader)
{
    if (fader->counter < fader->frame)
        fader->counter++;
}
