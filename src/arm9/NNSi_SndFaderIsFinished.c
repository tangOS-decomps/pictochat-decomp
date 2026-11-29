// decomp: module=unk_autoload_0 addr=0x023305d8 name=NNSi_SndFaderIsFinished
#include "include/nns_snd.h"

BOOL NNSi_SndFaderIsFinished(const NNSSndFader *fader)
{
    if (fader->counter >= fader->frame)
        return TRUE;
    return FALSE;
}
