// decomp: module=unk_autoload_0 addr=0x02330034 name=NNSi_SndArcStrmStopPlayer
#include "include/nns_sndarc_strm.h"

void NNSi_SndArcStrmStopPlayer(NNSSndArcStrmPlayer *player)
{
    FUN_02331374(G_023c0738);
    if (G_023bf050.work != NULL)
        FUN_02331374(G_023bf050.work + STRM_PEER_MUTEX_OFFSET);

    if (player->playFlag)
        NNS_SndStrmStop(&player->strm);
    if (player->activeFlag)
        player->stopCallback(player);

    NNSi_SndArcStrmReleasePlayer(player);

    FUN_023313c8(G_023c0738);
    if (G_023bf050.work != NULL)
        FUN_023313c8(G_023bf050.work + STRM_PEER_MUTEX_OFFSET);
}
