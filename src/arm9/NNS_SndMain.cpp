//cpp
// decomp: module=unk_autoload_0 addr=0x0232e7b0 name=NNS_SndMain
#pragma thumb on
#include "include/nns_snd.h"

extern "C" void NNSi_SndArcStrmMain(void);

// Once per frame: collect finished ARM7 replies, update players, capture and
// streams, then send the commands they queued.
extern "C" void NNS_SndMain(void)
{
    while (FUN_02337a28(SND_COMMAND_NOBLOCK) != NULL) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    FUN_02337b54(SND_COMMAND_NOBLOCK);
}
