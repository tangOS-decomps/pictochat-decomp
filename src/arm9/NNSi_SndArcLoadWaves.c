// decomp: module=unk_autoload_0 addr=0x0232fd24 name=NNSi_SndArcLoadWaves
#include "include/nns_sndarc.h"

// Loads, one by one, every wave of the archive in bank slot "slot" that one
// of the bank's PCM instruments uses.
BOOL NNSi_SndArcLoadWaves(SNDWaveArc *waveArc, const SNDBankData *bank, int slot, u32 fileId,
                          NNSSndHeapHandle heap)
{
    SNDInstPos pos = SND_GetFirstInstDataPos(bank);
    SNDInstData inst;

    if (bank == NULL)
        return FALSE;

    while (SND_GetNextInstData(bank, &inst, &pos)) {
        if (inst.type == SND_INST_PCM && slot == inst.param.wave[1]) {
            if (!NNSi_SndArcLoadSingleWave(waveArc, inst.param.wave[0], fileId, heap))
                return FALSE;
        }
    }

    return TRUE;
}
