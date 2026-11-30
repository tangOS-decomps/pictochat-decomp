// flags: -O4,p
#include "include/nns_snd.h"

#pragma push
#pragma thumb on

void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount)
{
    sPlayer[playerNo].playableSeqCount = (u16)seqCount;
}
#pragma pop

#pragma push
#pragma thumb on

void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag)
{
    sPlayer[playerNo].allocChBitFlag = chBitFlag;
}
#pragma pop

// Reserves size bytes of a sound heap for a player number's sequences.
BOOL NNS_SndPlayerCreateHeap(int playerNo, NNSSndHeapHandle heap, u32 size)
{
    NNSSndPlayerHeap *playerHeap;
    NNSSndHeapHandle sndHeap;
    void *buffer = NNS_SndHeapAlloc(heap, sizeof(NNSSndPlayerHeap) + size, NNSi_SndPlayerHeapDisposeCallback, 0, 0);

    if (buffer == NULL)
        return FALSE;

    playerHeap = (NNSSndPlayerHeap *)buffer;
    playerHeap->player = NULL;
    playerHeap->playerNo = playerNo;
    playerHeap->handle = NULL;
    sndHeap = NNS_SndHeapCreate(playerHeap + 1, size);
    if (sndHeap == NULL)
        return FALSE;
    playerHeap->handle = sndHeap;

    NNS_FndAppendListObject(&sPlayer[playerNo].heapList, playerHeap);
    return TRUE;
}

void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame)
{
    NNSi_SndStopSeq(handle->player, fadeFrame);
}

void NNS_SndPlayerStopSeqAll(int fadeFrame)
{
    int i;

    for (i = 0; i < NNS_SND_SEQ_PLAYER_NUM; i++) {
        NNSSndSeqPlayer *seqPlayer = &sSeqPlayer[i];

        if (seqPlayer->status != NNS_SND_SEQ_PLAYER_STATUS_FREE)
            NNSi_SndStopSeq(seqPlayer, fadeFrame);
    }
}

void NNS_SndHandleInit(NNSSndHandle *handle)
{
    handle->player = NULL;
}

// The sequence keeps playing; the handle just stops tracking it.
void NNS_SndHandleReleaseSeq(NNSSndHandle *handle)
{
    if (NNS_SndHandleIsValid(handle)) {
        handle->player->handle = NULL;
        handle->player = NULL;
    }
}

#pragma push
#pragma thumb on

int NNS_SndPlayerCountPlayingSeqByPlayerNo(int playerNo)
{
    return sPlayer[playerNo].playerList.numObjects;
}
#pragma pop

void NNS_SndPlayerSetVolume(NNSSndHandle *handle, int volume)
{
    if (NNS_SndHandleIsValid(handle))
        handle->player->volume = volume;
}

// Ramps the volume to targetVolume over frames (ignored while fading out).
void NNS_SndPlayerMoveVolume(NNSSndHandle *handle, int targetVolume, int frames)
{
    if (!NNS_SndHandleIsValid(handle))
        return;
    if (handle->player->status == NNS_SND_SEQ_PLAYER_STATUS_FADEOUT)
        return;
    NNSi_SndFaderSet(&handle->player->fader, targetVolume << 8, frames);
}

#pragma push
#pragma thumb on

void NNS_SndPlayerSetChannelPriority(NNSSndHandle *handle, int prio)
{
    if (NNS_SndHandleIsValid(handle))
        SND_SetPlayerChannelPriority(handle->player->playerNo, prio);
}
#pragma pop

#pragma push
#pragma thumb on

void NNS_SndPlayerSetTrackPitch(NNSSndHandle *handle, u32 trackBitMask, int pitch)
{
    if (NNS_SndHandleIsValid(handle))
        SND_SetTrackPitch(handle->player->playerNo, trackBitMask, pitch);
}
#pragma pop

#pragma push
#pragma thumb on

void NNS_SndPlayerSetTrackPan(NNSSndHandle *handle, u32 trackBitMask, int pan)
{
    if (NNS_SndHandleIsValid(handle))
        SND_SetTrackPan(handle->player->playerNo, trackBitMask, pan);
}
#pragma pop

void NNSi_SndPlayerSetSeqArcNo(NNSSndHandle *handle, int seqArcNo, int index)
{
    if (!NNS_SndHandleIsValid(handle))
        return;
    handle->player->unk_34 = 2;
    handle->player->unk_38 = seqArcNo;
    handle->player->unk_3a = index;
}

void NNSi_SndPlayerInit(void)
{
    int i;

    NNS_FndInitList(&sPrioList, 0x14);
    NNS_FndInitList(&sFreeList, 0x14);
    for (i = 0; i < NNS_SND_SEQ_PLAYER_NUM; i++) {
        NNSSndSeqPlayer *seqPlayer = &sSeqPlayer[i];

        seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_FREE;
        seqPlayer->playerNo = i;
        NNS_FndAppendListObject(&sFreeList, seqPlayer);
    }

    for (i = 0; i < NNS_SND_PLAYER_NUM; i++) {
        NNSiSndPlayer *player = &sPlayer[i];

        NNS_FndInitList(&player->playerList, 0xc);
        NNS_FndInitList(&player->heapList, 0);
        player->volume = 127;
        player->playableSeqCount = 1;
        player->allocChBitFlag = 0;
    }
}

#define SND_VOLUME_MIN (-32768)
#define SND_VOLUME_MAX 32767

void NNSi_SndPlayerMain(void)
{
    NNSSndSeqPlayer *next;
    u32 playerStatus = SND_GetPlayerStatus();
    NNSSndSeqPlayer *seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, NULL);

    while (seqPlayer != NULL) {
        next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, seqPlayer);

        if (!seqPlayer->activeFlag && SND_IsFinishedCommandTag(seqPlayer->commandTag))
            seqPlayer->activeFlag = TRUE;

        if (seqPlayer->activeFlag && !(playerStatus & (1 << seqPlayer->playerNo))) {
            // The ARM7 finished the sequence on its own.
            NNSi_SndShutdownPlayer(seqPlayer);
        } else {
            int volume;
            int extDecibel, seqDecibel, playerDecibel, fadeDecibel;

            NNSi_SndFaderUpdate(&seqPlayer->fader);
            extDecibel = SND_CalcDecibelSquare(seqPlayer->extVolume);
            seqDecibel = SND_CalcDecibelSquare(seqPlayer->volume);
            playerDecibel = SND_CalcDecibelSquare(seqPlayer->player->volume);
            fadeDecibel = SND_CalcDecibelSquare(NNSi_SndFaderGet(&seqPlayer->fader) >> 8);
            volume = seqDecibel + extDecibel + playerDecibel + fadeDecibel;
            if (volume < SND_VOLUME_MIN)
                volume = SND_VOLUME_MIN;
            else if (volume > SND_VOLUME_MAX)
                volume = SND_VOLUME_MAX;

            if (volume != seqPlayer->outVolume) {
                SND_SetPlayerVolume(seqPlayer->playerNo, volume);
                seqPlayer->outVolume = volume;
            }

            if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FADEOUT
                && NNSi_SndFaderIsFinished(&seqPlayer->fader))
                NNSi_SndForceStopSeq(seqPlayer);

            if (seqPlayer->startFlag) {
                SND_StartPreparedSeq(seqPlayer->playerNo);
                seqPlayer->startFlag = FALSE;
            }
        }
        seqPlayer = next;
    }
}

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

void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seqPlayer)
{
    NNSi_SndShutdownPlayer(seqPlayer);
}

void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seqPlayer, const void *seqBase, u32 seqOffset,
                            const void *bank)
{
    NNSiSndPlayer *player = seqPlayer->player;

    SND_PrepareSeq(seqPlayer->playerNo, seqBase, seqOffset, bank);
    if (player->allocChBitFlag != 0)
        SND_SetTrackAllocatableChannel(seqPlayer->playerNo, 0xffff, player->allocChBitFlag);

    NNSi_SndInitPlayer(seqPlayer);
    seqPlayer->commandTag = SND_GetCurrentCommandTag();
    seqPlayer->startFlag = TRUE;
    seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_PLAY;
}

// Stops at once, or fades out over fadeFrame frames at the lowest priority.
void NNSi_SndStopSeq(NNSSndSeqPlayer *seqPlayer, int fadeFrame)
{
    if (seqPlayer == NULL)
        return;
    if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FREE)
        return;

    if (fadeFrame == 0) {
        NNSi_SndForceStopSeq(seqPlayer);
        return;
    }
    NNSi_SndFaderSet(&seqPlayer->fader, 0, fadeFrame);
    NNSi_SndSetPlayerPriority(seqPlayer, 0);
    seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_FADEOUT;
}

// Lends the first free heap of a player number to a sequence player.
NNSSndHeapHandle NNSi_SndAllocPlayerHeap(int playerNo, NNSSndSeqPlayer *seqPlayer)
{
    NNSSndPlayerHeap *heap = (NNSSndPlayerHeap *)NNS_FndGetNextListObject(&sPlayer[playerNo].heapList, NULL);

    if (heap == NULL)
        return NULL;
    NNS_FndRemoveListObject(&sPlayer[playerNo].heapList, heap);
    heap->player = seqPlayer;
    seqPlayer->heap = heap;
    NNS_SndHeapClear(heap->handle);
    return heap->handle;
}

void NNSi_SndInitPlayer(NNSSndSeqPlayer *seqPlayer)
{
    seqPlayer->pauseFlag = 0;
    seqPlayer->activeFlag = 0;
    seqPlayer->startFlag = 0;
    seqPlayer->unk_34 = 0;
    seqPlayer->outVolume = 0;
    seqPlayer->volume = 127;
    seqPlayer->extVolume = 127;
    NNSi_SndFaderInit(&seqPlayer->fader);
    NNSi_SndFaderSet(&seqPlayer->fader, 127 << 8, 1);
}

// Keeps the player list sorted by priority, lowest first.
void NNSi_SndInsertPlayerList(NNSiSndPlayer *player, NNSSndSeqPlayer *seqPlayer)
{
    NNSSndSeqPlayer *next = NULL;

    while ((next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&player->playerList, next)) != NULL) {
        if (seqPlayer->prio < next->prio)
            break;
    }
    NNS_FndInsertListObject(&player->playerList, next, seqPlayer);
    seqPlayer->player = player;
}

// Keeps the priority list sorted, lowest first (the first to be bumped).
void NNSi_SndInsertPrioList(NNSSndSeqPlayer *seqPlayer)
{
    NNSSndSeqPlayer *next = NULL;

    while ((next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, next)) != NULL) {
        if (seqPlayer->prio < next->prio)
            break;
    }
    NNS_FndInsertListObject(&sPrioList, next, seqPlayer);
}

#pragma push
#pragma thumb on

void NNSi_SndForceStopSeq(NNSSndSeqPlayer *seqPlayer)
{
    // A fade-out was in progress: silence it before the hard stop.
    if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FADEOUT)
        SND_SetPlayerVolume(seqPlayer->playerNo, SND_VOLUME_DB_MIN);
    SND_StopSeq(seqPlayer->playerNo);
    NNSi_SndShutdownPlayer(seqPlayer);
}
#pragma pop

// Takes a free sequence player, or stops the lowest-priority one if it ranks
// no higher than prio.
NNSSndSeqPlayer *NNSi_SndAllocSeqPlayer(int prio)
{
    NNSSndSeqPlayer *seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sFreeList, NULL);

    if (seqPlayer == NULL) {
        seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, NULL);
        if (prio < seqPlayer->prio)
            return NULL;
        NNSi_SndForceStopSeq(seqPlayer);
    }

    NNS_FndRemoveListObject(&sFreeList, seqPlayer);
    seqPlayer->prio = prio;
    NNSi_SndInsertPrioList(seqPlayer);
    return seqPlayer;
}

// Detaches a stopped sequence player from its handle, player number and heap
// and returns it to the free list.
void NNSi_SndShutdownPlayer(NNSSndSeqPlayer *seqPlayer)
{
    NNSiSndPlayer *player;

    if (seqPlayer->handle != NULL) {
        seqPlayer->handle->player = NULL;
        seqPlayer->handle = NULL;
    }

    player = seqPlayer->player;
    NNS_FndRemoveListObject(&player->playerList, seqPlayer);
    seqPlayer->player = NULL;

    if (seqPlayer->heap != NULL) {
        NNS_FndAppendListObject(&player->heapList, seqPlayer->heap);
        seqPlayer->heap->player = NULL;
        seqPlayer->heap = NULL;
    }

    NNS_FndRemoveListObject(&sPrioList, seqPlayer);
    NNS_FndAppendListObject(&sFreeList, seqPlayer);
    seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_FREE;
}

// Sound heap callback for a player heap block being released.
void NNSi_SndPlayerHeapDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    NNSSndPlayerHeap *heap = (NNSSndPlayerHeap *)mem;

    if (heap->handle == NULL)
        return;

    NNS_SndHeapDestroy(heap->handle);
    if (heap->player != NULL)
        heap->player->heap = NULL;
    else
        NNS_FndRemoveListObject(&sPlayer[heap->playerNo].heapList, heap);
}

void NNSi_SndSetPlayerPriority(NNSSndSeqPlayer *seqPlayer, int prio)
{
    NNSiSndPlayer *player = seqPlayer->player;

    if (player != NULL) {
        NNS_FndRemoveListObject(&player->playerList, seqPlayer);
        seqPlayer->player = NULL;
    }
    NNS_FndRemoveListObject(&sPrioList, seqPlayer);

    seqPlayer->prio = prio;
    if (player != NULL)
        NNSi_SndInsertPlayerList(player, seqPlayer);
    NNSi_SndInsertPrioList(seqPlayer);
}
