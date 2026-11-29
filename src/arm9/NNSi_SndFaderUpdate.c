// decomp: module=unk_autoload_0 addr=0x023305c8 name=NNSi_SndFaderUpdate
#include "include/nns_snd.h"

void NNSi_SndFaderUpdate(NNSSndFader *fader)
{
    if (fader->counter < fader->frame)
        fader->counter++;
}
