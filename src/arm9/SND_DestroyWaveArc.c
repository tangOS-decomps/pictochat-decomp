// decomp: module=unk_autoload_0 addr=0x02338074 name=SND_DestroyWaveArc
// Detaches every bank link that still points at this archive before it is freed.

#include "include/snd_bank.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/snd.h"

#pragma thumb on

void SND_DestroyWaveArc(SNDWaveArc *waveArc)
{
    SNDWaveArcLink *link;

    SNDi_LockMutex();

    link = waveArc->topLink;
    while (link != NULL) {
        SNDWaveArcLink *next = link->next;

        link->waveArc = NULL;
        link->next = NULL;
        DC_StoreRange(link, sizeof(SNDWaveArcLink));
        link = next;
    }

    SNDi_UnlockMutex();
}
