// decomp: module=unk_autoload_0 addr=0x02330590 name=NNSi_SndFaderSet
#include "include/nns_snd.h"

void NNSi_SndFaderSet(NNSSndFader *fader, int target, int frame)
{
    fader->origin = NNSi_SndFaderGet(fader);
    fader->target = target;
    fader->frame = frame;
    fader->counter = 0;
}
