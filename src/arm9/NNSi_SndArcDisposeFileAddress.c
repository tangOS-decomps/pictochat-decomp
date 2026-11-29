// decomp: module=unk_autoload_0 addr=0x0232fbd8 name=NNSi_SndArcDisposeFileAddress
#include "include/nns_sndarc.h"
#include "include/nitro/os/interrupt.h"

// A heap block holding an archive file is going away: forget its address in
// the archive that loaded it, unless the entry already points elsewhere.
void NNSi_SndArcDisposeFileAddress(void *mem, NNSSndArc *arc, u32 fileId)
{
    if (arc != NULL) {
        u32 enabled = OS_DisableInterrupts();
        NNSSndArc *prev = NNS_SndArcSetCurrent(arc);

        if (mem == NNS_SndArcGetFileAddress(fileId))
            NNSi_SndArcSetFileAddress(fileId, NULL);

        NNS_SndArcSetCurrent(prev);
        OS_RestoreInterrupts(enabled);
    }
}
