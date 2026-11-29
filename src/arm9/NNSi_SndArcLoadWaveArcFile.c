// decomp: module=unk_autoload_0 addr=0x0232facc name=NNSi_SndArcLoadWaveArcFile
#include "include/nns_sndarc.h"

SNDWaveArc *NNSi_SndArcLoadWaveArcFile(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr)
{
    SNDWaveArc *data = NNS_SndArcGetFileAddress(fileId);

    if (data == NULL) {
        data = NNSi_SndArcLoadFile(fileId, NNSi_SndArcWaveArcDisposeCallback, (u32)(bSetAddr ? NNS_SndArcGetCurrent() : NULL), fileId, heap);
        if (bSetAddr && data != NULL)
            NNSi_SndArcSetFileAddress(fileId, data);
    }

    return data;
}
