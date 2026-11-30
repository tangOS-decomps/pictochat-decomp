// flags: -O4,s
#include "include/snd_seq_player_arm7.h"
#include "include/nds/types.h"
#include "include/nitro/snd/snd.h"

#pragma push
// Marks every player and track free and numbers the players.

#pragma thumb on
#pragma opt_strength_reduction off

void SND_SeqInit(void)
{
    int i;

    for (i = 0; i < SND_PLAYER_NUM; i++) {
        G_03805d7c[i].activeFlag = FALSE;
        G_03805d7c[i].myNo = (u8)i;
    }
    for (i = 0; i < SND_TRACK_NUM; i++) {
        G_03805fbc[i].activeFlag = FALSE;
    }
}
#pragma pop

#pragma push
// Reads the next byte out of the windowed cache at G_03805828: if the cursor
// has fallen outside the currently-loaded [start, end) window the window is
// refilled first, then the byte is fetched relative to the window start and the
// cursor advances.

#pragma thumb on

typedef struct Window {
    u32 f0;
    u32 start;
    u32 end;
} Window;

typedef struct Reader {
    char pad[0x28];
    u32 pos;
} Reader;

extern Window G_0380581c;
extern u8 G_03805828[];
extern void SndSeq_LoadCache(u32 pos);

u8 SndSeq_FetchByte(Reader *r)
{
    u32 pos = r->pos;
    u8 v;

    if (pos < G_0380581c.start || pos >= G_0380581c.end) {
        SndSeq_LoadCache(pos);
    }
    v = G_03805828[pos - G_0380581c.start];
    r->pos++;
    return v;
}
#pragma pop

#pragma push
#pragma thumb on

void SND_StartPreparedSeq(int playerNo)
{
    G_03805d7c[playerNo].preparedFlag = 1;
}
#pragma pop

#pragma push
#pragma thumb on

extern void FUN_022c878c(int playerNo, const void *seqBase, u32 seqOffset, SNDBankData *bank);

void SND_StartSeq(int playerNo, const void *seqBase, u32 seqOffset, SNDBankData *bank)
{
    FUN_022c878c(playerNo, seqBase, seqOffset, bank);
    G_03805d7c[playerNo].preparedFlag = TRUE;
}
#pragma pop

#pragma push
#pragma thumb on

void SND_StopSeq(int playerNo)
{
    SNDPlayer *player = &G_03805d7c[playerNo];

    if (player->activeFlag) {
        SndSeq_StopPlayer(player);
        if (G_03805838 != NULL)
            G_03805838->playerStatus &= ~(1 << playerNo);
    }
}
#pragma pop

#pragma push
#pragma thumb on

void SND_PauseSeq(int playerNo, BOOL flag)
{
    SNDPlayer *player = &G_03805d7c[playerNo];

    player->pauseFlag = (u8)flag;
    if (flag) {
        int i;
        for (i = 0; i < SND_TRACK_NUM_PER_PLAYER; i++) {
            SNDTrack *track = SndSeq_GetPlayerTrack(player, i);
            if (track) {
                SndSeq_ReleaseTrackChannels(track, player, 127);
                SndSeq_FreeTrackChannels(track);
            }
        }
    }
}
#pragma pop

#pragma push
// Fast-forwards a player by tick ticks with the interval timer stopped, then adds
// the ticks actually run to the shared work counter.

#pragma thumb on

extern int FUN_022c8f84(SNDPlayer *player, int doPeriodicProc);

void SND_SkipSeq(int playerNo, u32 tick)
{
    SNDPlayer *player = &G_03805d7c[playerNo];
    int i;
    u32 count;

    for (i = 0; i < SND_TRACK_NUM_PER_PLAYER; i++) {
        SNDTrack *track = SndSeq_GetPlayerTrack(player, i);
        if (track) {
            SndSeq_ReleaseTrackChannels(track, player, 127);
            SndSeq_FreeTrackChannels(track);
        }
    }
    SND_StopIntervalTimer();
    for (count = 0; count < tick; count++) {
        if (FUN_022c8f84(player, 0)) {
            SndSeq_StopPlayer(player);
            break;
        }
    }
    SND_StartIntervalTimer();
    if (G_03805838 != NULL)
        G_03805838->player[player->myNo].tickCounter += count;
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SetTrackMute(int playerNo, u32 trackBitMask, int muteMode)
{
    SNDPlayer *player = &G_03805d7c[playerNo];
    int i;

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            SNDTrack *track = SndSeq_GetPlayerTrack(player, i);
            if (track)
                SndSeq_SetTrackMute(track, player, muteMode);
        }
    }
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask)
{
    SNDPlayer *player = &G_03805d7c[playerNo];
    int i;

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            SNDTrack *track = SndSeq_GetPlayerTrack(player, i);
            if (track) {
                track->channelMask = (u16)chBitMask;
                track->channelMaskFlag = TRUE;
            }
        }
    }
}
#pragma pop

#pragma push
// Stops every active player that has a track reading sequence data in [start, end].

#pragma thumb on

void SND_InvalidateSeq(const void *start, const void *end)
{
    int i;
    int j;

    for (i = 0; i < SND_PLAYER_NUM; i++) {
        if (!G_03805d7c[i].activeFlag)
            continue;
        for (j = 0; j < SND_TRACK_NUM_PER_PLAYER; j++) {
            SNDTrack *track = SndSeq_GetPlayerTrack(&G_03805d7c[i], j);
            if (track == NULL)
                continue;
            if (start <= (const void *)track->cur && (const void *)track->cur <= end) {
                SndSeq_StopPlayer(&G_03805d7c[i]);
                break;
            }
        }
    }
}
#pragma pop

#pragma push
#pragma thumb on

void SND_InvalidateBank(const void *start, const void *end)
{
    int i;

    for (i = 0; i < SND_PLAYER_NUM; i++) {
        SNDPlayer *player = &G_03805d7c[i];
        if (player->activeFlag && start <= (const void *)player->bank && (const void *)player->bank <= end)
            SndSeq_StopPlayer(player);
    }
}
#pragma pop

#pragma push
#pragma thumb on

void SNDi_SetPlayerParam(int playerNo, unsigned int offset, unsigned int data, int size)
{
    unsigned char *p = (unsigned char *)&G_03805d7c[playerNo];

    switch (size) {
    case 1:
        *(unsigned char *)(p + offset) = (unsigned char)data;
        break;
    case 2:
        *(unsigned short *)(p + offset) = (unsigned short)data;
        break;
    case 4:
        *(unsigned int *)(p + offset) = data;
        break;
    }
}
#pragma pop

#pragma push
#pragma thumb on

void SNDi_SetTrackParam(int playerNo, u32 trackBitMask, u32 offset, u32 data, int size)
{
    int i;
    SNDPlayer *player = &G_03805d7c[playerNo];

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            u8 *track = (u8 *)SndSeq_GetPlayerTrack(player, i);
            if (track) {
                switch (size) {
                case 1:
                    *(unsigned char *)(track + offset) = (unsigned char)data;
                    break;
                case 2:
                    *(unsigned short *)(track + offset) = (unsigned short)data;
                    break;
                case 4:
                    *(unsigned int *)(track + offset) = data;
                    break;
                }
            }
        }
    }
}
#pragma pop
