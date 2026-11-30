// flags: -O4,s -thumb
#include "include/snd_seq_player_arm7.h"

// Frees every channel the track is playing on and empties its list.
void SndSeq_FreeTrackChannels(SNDTrack *track)
{
    SNDExChannel *chp;

    for (chp = track->channelList; chp != NULL; chp = chp->nextLink) {
        SND_FreeExChannel(chp);
    }

    track->channelList = NULL;
}
