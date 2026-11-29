// decomp: module=unk_autoload_0 addr=0x02330584 name=NNSi_SndFaderInit
#include "include/nns_snd.h"

void NNSi_SndFaderInit(NNSSndFader *fader)
{
    fader->origin = fader->target = 0;
    fader->counter = fader->frame = 0;
}
