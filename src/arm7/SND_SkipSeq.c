// decomp: module=arm7 addr=0x022c89b8 name=SND_SkipSeq
// flags: -O4,s

// Fast-forwards a player by tick ticks with the interval timer stopped, then adds
// the ticks actually run to the shared work counter.

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

typedef struct SNDSharedPlayer {
    unsigned int tickCounter;
    unsigned char unk04[0x20];
} SNDSharedPlayer;

extern void *SndSeq_GetPlayerTrack(SNDSeqPlayer *player, int trackNo);
extern void SndSeq_ReleaseTrackChannels(void *track, SNDSeqPlayer *player, int release);
extern void SndSeq_FreeTrackChannels(void *track);
extern void SND_StopIntervalTimer(void);
extern void SND_StartIntervalTimer(void);
extern int FUN_022c8f84(SNDSeqPlayer *player, int doPeriodicProc);
extern void SndSeq_StopPlayer(SNDSeqPlayer *player);

void SND_SkipSeq(int playerNo, unsigned int tick)
{
    SNDSeqPlayer *player = &G_03805d7c[playerNo];
    int i;
    unsigned int count;

    for (i = 0; i < 16; i++) {
        void *track = SndSeq_GetPlayerTrack(player, i);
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
    if (G_03805838 != 0)
        ((SNDSharedPlayer *)((char *)G_03805838 + 0x40))[player->myNo].tickCounter += count;
}
