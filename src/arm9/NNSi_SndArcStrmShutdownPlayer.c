// decomp: module=unk_autoload_0 addr=0x02330004 name=NNSi_SndArcStrmShutdownPlayer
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
