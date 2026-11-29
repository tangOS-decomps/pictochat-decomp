// decomp: module=unk_autoload_0 addr=0x0232ebc0 name=NNSi_SndPlayerAllocSeqPlayer
#include "include/nns_snd.h"

// Gets a sequence player for handle under a player number, bumping the
// lowest-priority sequence of that number when it is at its limit.
NNSSndSeqPlayer *NNSi_SndPlayerAllocSeqPlayer(NNSSndHandle *handle, int playerNo, int prio)
{
    NNSiSndPlayer *player = &sPlayer[playerNo];
    NNSSndSeqPlayer *seqPlayer;

    if (NNS_SndHandleIsValid(handle))
        NNS_SndHandleReleaseSeq(handle);

    if (player->playerList.numObjects >= player->playableSeqCount) {
        seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&player->playerList, NULL);
        if (seqPlayer == NULL)
            return NULL;
        if (prio < seqPlayer->prio)
            return NULL;
        NNSi_SndForceStopSeq(seqPlayer);
    }

    seqPlayer = NNSi_SndAllocSeqPlayer(prio);
    if (seqPlayer == NULL)
        return NULL;

    NNSi_SndInsertPlayerList(player, seqPlayer);
    seqPlayer->handle = handle;
    handle->player = seqPlayer;
    return seqPlayer;
}
