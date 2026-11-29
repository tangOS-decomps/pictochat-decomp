// decomp: module=unk_autoload_0 addr=0x023300ec name=NNSi_SndArcStrmReleaseChannel
#include "include/nns_sndarc_strm.h"

void NNSi_SndArcStrmReleaseChannel(NNSSndArcStrmPlayer *player)
{
    if (player->channelRefCount == 0)
        return;

    player->channelRefCount--;
    if (player->channelRefCount == 0)
        NNS_SndStrmFreeChannel(&player->strm);
}
