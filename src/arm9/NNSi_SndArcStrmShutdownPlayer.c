#include "include/nns_sndarc_strm.h"

void NNSi_SndArcStrmShutdownPlayer(NNSSndArcStrmPlayer *player)
{
    if (player->handle != NULL) {
        player->handle->player = NULL;
        player->handle = NULL;
    }

    player->activeFlag = FALSE;
    player->startReqFlag = FALSE;
    player->playFlag = FALSE;
}
