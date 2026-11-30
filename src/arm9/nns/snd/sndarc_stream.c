// flags: -O4,p
#include "include/nns_sndarc_strm.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/interrupt.h"

#pragma push
#pragma thumb on

// Per-frame stream update: starts requested streams, applies volume and fades,
// stops players whose fade-out finished.
void NNSi_SndArcStrmMain(void)
{
    NNSSndArcStrmPlayer *player = sStrmPlayer;
    int volume;
    int volDecibel, fadeDecibel, strmDecibel;
    int i;

    for (i = 0; i < NNS_SND_ARC_STRM_PLAYER_NUM; i++, player++) {
        if (!player->activeFlag)
            continue;

        if (player->unk_11c == NULL) {
            NNSi_SndArcStrmStopPlayer(player);
            continue;
        }

        if (player->startReqFlag && player->unk_120 != NULL) {
            NNS_SndStrmStart(&player->strm);
            player->playFlag = TRUE;
            player->startReqFlag = FALSE;
        }

        if (!player->playFlag)
            continue;

        NNSi_SndFaderUpdate(&player->fader);

        volDecibel = SND_CalcDecibelSquare(player->volume);
        fadeDecibel = SND_CalcDecibelSquare(NNSi_SndFaderGet(&player->fader) >> 8);
        strmDecibel = SND_CalcDecibelSquare(player->unk_160);
        volume = fadeDecibel + volDecibel + strmDecibel;
        if (volume != player->curVolume) {
            NNS_SndStrmSetVolume(&player->strm, volume);
            player->curVolume = volume;
        }

        if (player->stopOnFadeFlag && NNSi_SndFaderIsFinished(&player->fader))
            NNSi_SndArcStrmStopPlayer(player);
    }
}
#pragma pop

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

void NNSi_SndArcStrmStopPlayer(NNSSndArcStrmPlayer *player)
{
    OS_LockMutex(&G_023c0738);
    if (G_023bf050.work != NULL)
        OS_LockMutex(&G_023bf050.work->mutex);

    if (player->playFlag)
        NNS_SndStrmStop(&player->strm);
    if (player->activeFlag)
        player->stopCallback(player);

    NNSi_SndArcStrmReleasePlayer(player);

    OS_UnlockMutex(&G_023c0738);
    if (G_023bf050.work != NULL)
        OS_UnlockMutex(&G_023bf050.work->mutex);
}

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

void NNSi_SndArcStrmReleaseChannel(NNSSndArcStrmPlayer *player)
{
    if (player->channelRefCount == 0)
        return;

    player->channelRefCount--;
    if (player->channelRefCount == 0)
        NNS_SndStrmFreeChannel(&player->strm);
}

// Drops every queued command for this player from the list.
void NNSi_SndArcStrmCancelCommands(NNSFndList *list, NNSSndArcStrmPlayer *player)
{
    u32 enabled = OS_DisableInterrupts();
    NNSiSndArcStrmCommand *command = NNS_FndGetNextListObject(list, NULL);
    NNSiSndArcStrmCommand *next;

    while (command != NULL) {
        next = NNS_FndGetNextListObject(list, command);
        if (command->player == player) {
            NNS_FndRemoveListObject(list, command);
            NNSi_SndArcStrmFreeCommand(command);
        }
        command = next;
    }

    OS_RestoreInterrupts(enabled);
}

void NNSi_SndArcStrmFreeCommand(NNSiSndArcStrmCommand *command)
{
    u32 enabled = OS_DisableInterrupts();
    NNS_FndAppendListObject(&sFreeCommandList, command);
    OS_RestoreInterrupts(enabled);
}
