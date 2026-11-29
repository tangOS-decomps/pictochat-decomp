// decomp: module=unk_autoload_0 addr=0x0232e7b0 name=NNS_SndMain
#pragma thumb on
#include "include/nns_snd.h"
#include "include/nitro/snd/snd.h"

void NNSi_SndArcStrmMain(void);

// Once per frame: collect finished ARM7 replies, update players, capture and
// streams, then send the commands they queued.
void NNS_SndMain(void)
{
    while (SND_RecvCommandReply(SND_COMMAND_NOBLOCK) != NULL) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(SND_COMMAND_NOBLOCK);
}
