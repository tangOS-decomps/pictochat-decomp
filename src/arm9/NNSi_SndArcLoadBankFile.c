// decomp: module=unk_autoload_0 addr=0x0232fa88 name=NNSi_SndArcLoadBankFile
#include "include/nns_sndarc.h"

SNDBankData *NNSi_SndArcLoadBankFile(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr)
{
    SNDBankData *data = NNS_SndArcGetFileAddress(fileId);

    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, NNSi_SndArcBankDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId, heap);
        if (bSetAddr && data != NULL)
            NNSi_SndArcSetFileAddress(fileId, data);
    }

    return data;
}
