// flags: -O4,p
#include "include/nns_sndarc.h"
#include "include/nns_snd.h"

const NNSSndSeqArcSeqInfo *NNS_SndSeqArcGetSeqInfo(const NNSSndSeqArc *seqArc, int index)
{
    const NNSSndSeqArcSeqInfo *info;

    if (index < 0)
        return NULL;
    if (index >= seqArc->count)
        return NULL;

    info = &seqArc->info[index];
    if (info->offset == 0xffffffff)
        return NULL;

    return info;
}

void NNSi_SndFaderInit(NNSSndFader *fader)
{
    fader->origin = fader->target = 0;
    fader->counter = fader->frame = 0;
}

void NNSi_SndFaderSet(NNSSndFader *fader, int target, int frame)
{
    fader->origin = NNSi_SndFaderGet(fader);
    fader->target = target;
    fader->frame = frame;
    fader->counter = 0;
}

int NNSi_SndFaderGet(const NNSSndFader *fader)
{
    if (fader->counter >= fader->frame)
        return fader->target;

    return fader->origin + (fader->target - fader->origin) * fader->counter / fader->frame;
}

void NNSi_SndFaderUpdate(NNSSndFader *fader)
{
    if (fader->counter < fader->frame)
        fader->counter++;
}

BOOL NNSi_SndFaderIsFinished(const NNSSndFader *fader)
{
    if (fader->counter >= fader->frame)
        return TRUE;
    return FALSE;
}
