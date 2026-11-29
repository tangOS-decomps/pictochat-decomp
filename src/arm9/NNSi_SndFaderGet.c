// decomp: module=unk_autoload_0 addr=0x023305a8 name=NNSi_SndFaderGet
#include "include/nns_snd.h"

int NNSi_SndFaderGet(const NNSSndFader *fader)
{
    if (fader->counter >= fader->frame)
        return fader->target;

    return fader->origin + (fader->target - fader->origin) * fader->counter / fader->frame;
}
