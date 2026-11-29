// decomp: module=unk_autoload_0 addr=0x023300a0 name=NNSi_SndArcStrmReleasePlayer
#include "include/nns_sndarc_strm.h"

void NNSi_SndArcStrmReleasePlayer(NNSSndArcStrmPlayer *player)
{
    if (!player->activeFlag)
        return;

    NNSi_SndArcStrmReleaseChannel(player);
    player->releaseCallback(player);

    NNSi_SndArcStrmCancelCommands(&G_023c0750, player);
    if (G_023bf050.work != NULL)
        NNSi_SndArcStrmCancelCommands((NNSFndList *)(G_023bf050.work + STRM_PEER_LIST_OFFSET), player);

    NNSi_SndArcStrmShutdownPlayer(player);
}
