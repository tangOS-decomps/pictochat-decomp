// decomp: module=arm7 addr=0x022c8d88 name=SndSeq_ReleaseTrackChannels
// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

// Pushes the track's settings to its channels one last time, then releases
// every channel still playing, with a new release rate when release >= 0.

#pragma thumb on

void SndSeq_ReleaseTrackChannels(SNDTrack *track, const SNDPlayer *player, int release)
{
    SNDExChannel *chp;

    SndSeq_UpdateTrackChannels(track, player, 0);
    for (chp = track->channelList; chp != NULL; chp = chp->nextLink) {
        if (SND_IsExChannelActive(chp)) {
            if (release >= 0) {
                SND_SetExChannelRelease(chp, (u8)release);
            }
            chp->prio = 1;
            SND_ReleaseExChannel(chp);
        }
    }
}
