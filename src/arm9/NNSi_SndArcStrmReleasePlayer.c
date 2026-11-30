#include "include/nns_sndarc_strm.h"

void NNSi_SndArcStrmReleasePlayer(NNSSndArcStrmPlayer *player)
{
    if (!player->activeFlag)
        return;

    NNSi_SndArcStrmReleaseChannel(player);
    player->releaseCallback(player);

    NNSi_SndArcStrmCancelCommands(&G_023c0750, player);
    if (G_023bf050.work != NULL)
        NNSi_SndArcStrmCancelCommands(&G_023bf050.work->commandList, player);

    NNSi_SndArcStrmShutdownPlayer(player);
}
