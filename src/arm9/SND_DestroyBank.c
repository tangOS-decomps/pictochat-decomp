// decomp: module=unk_autoload_0 addr=0x02338020 name=SND_DestroyBank
// Unlinks every wave archive the bank uses before the bank is freed.

#include "include/snd_bank.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/snd.h"

#pragma thumb on

void SND_DestroyBank(SNDBankData *bank)
{
    SNDWaveArc *waveArc;
    SNDWaveArcLink *prev;
    int i;

    SNDi_LockMutex();

    for (i = 0; i < SND_BANK_TO_WAVEARC_MAX; i++) {
        waveArc = bank->waveArcLink[i].waveArc;
        if (waveArc == NULL) {
            continue;
        }

        if (&bank->waveArcLink[i] == waveArc->topLink) {
            waveArc->topLink = bank->waveArcLink[i].next;
            DC_StoreRange(waveArc, sizeof(SNDWaveArc));
        } else {
            for (prev = waveArc->topLink; prev != NULL; prev = prev->next) {
                if (&bank->waveArcLink[i] == prev->next) {
                    break;
                }
            }
            prev->next = bank->waveArcLink[i].next;
            DC_StoreRange(prev, sizeof(SNDWaveArcLink));
        }
    }

    SNDi_UnlockMutex();
}

