// decomp: module=unk_autoload_0 addr=0x0232f9c8 name=NNSi_SndArcLoadWaveArc
#include "include/nns_sndarc.h"

SNDWaveArc *NNSi_SndArcLoadWaveArcTable(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);

int NNSi_SndArcLoadWaveArc(int waveArcNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                           SNDWaveArc **pData)
{
    const NNSSndArcWaveArcInfo *info = NNS_SndArcGetWaveArcInfo(waveArcNo);
    SNDWaveArc *waveArc;

    if (info == NULL)
        return NNS_SND_ARC_LOAD_ERR_INVALID_WAVEARC_NO;

    if (loadFlag & NNS_SND_ARC_LOAD_WAVE) {
        if (info->flags & NNS_SND_ARC_WAVEARC_SINGLE_LOAD)
            waveArc = NNSi_SndArcLoadWaveArcTable(info->fileId, heap, bSetAddr);
        else
            waveArc = NNSi_SndArcLoadWaveArcFile(info->fileId, heap, bSetAddr);
        if (waveArc == NULL)
            return NNS_SND_ARC_LOAD_ERR_NO_MEMORY_WAVEARC;
    } else {
        waveArc = NNS_SndArcGetFileAddress(info->fileId);
    }

    if (pData != NULL)
        *pData = waveArc;

    return NNS_SND_ARC_LOAD_SUCCESS;
}
