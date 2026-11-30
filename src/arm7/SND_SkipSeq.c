// decomp: module=arm7 addr=0x022c89b8 name=SND_SkipSeq
// flags: -O4,s

// Fast-forwards a player by tick ticks with the interval timer stopped, then adds
// the ticks actually run to the shared work counter.

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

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
