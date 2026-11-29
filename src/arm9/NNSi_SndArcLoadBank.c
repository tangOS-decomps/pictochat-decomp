// decomp: module=unk_autoload_0 addr=0x0232f900 name=NNSi_SndArcLoadBank
#include "include/nns_sndarc.h"

int NNSi_SndArcLoadBank(int bankNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                        SNDBankData **pData)
{
    const NNSSndArcBankInfo *info = NNS_SndArcGetBankInfo(bankNo);
    const NNSSndArcWaveArcInfo *waveArcInfo;
    SNDBankData *bank;
    SNDWaveArc *waveArc;
    int result;
    int i;

    if (info == NULL)
        return NNS_SND_ARC_LOAD_ERR_INVALID_BANK_NO;

    if (loadFlag & NNS_SND_ARC_LOAD_BANK) {
        bank = NNSi_SndArcLoadBankFile(info->fileId, heap, bSetAddr);
        if (bank == NULL)
            return NNS_SND_ARC_LOAD_ERR_NO_MEMORY_BANK;
    } else {
        bank = NNS_SndArcGetFileAddress(info->fileId);
    }

    for (i = 0; i < SND_BANK_TO_WAVEARC_MAX; i++) {
        if (info->waveArcNo[i] == 0xffff)
            continue;

        waveArcInfo = NNS_SndArcGetWaveArcInfo(info->waveArcNo[i]);
        if (waveArcInfo == NULL)
            return NNS_SND_ARC_LOAD_ERR_INVALID_WAVEARC_NO;

        result = NNSi_SndArcLoadWaveArc(info->waveArcNo[i], loadFlag, heap, bSetAddr, &waveArc);
        if (result != NNS_SND_ARC_LOAD_SUCCESS)
            return result;

        if ((waveArcInfo->flags & NNS_SND_ARC_WAVEARC_SINGLE_LOAD) && (loadFlag & NNS_SND_ARC_LOAD_WAVE)) {
            if (!NNSi_SndArcLoadWaves(waveArc, bank, i, waveArcInfo->fileId, heap))
                return NNS_SND_ARC_LOAD_ERR_NO_MEMORY_WAVEARC;
        }

        if (bank != NULL && waveArc != NULL)
            FUN_02337fa0(bank, i, waveArc);
    }

    if (pData != NULL)
        *pData = bank;

    return NNS_SND_ARC_LOAD_SUCCESS;
}
