// decomp: module=arm7 addr=0x022c8e6c name=SndSeq_ChannelCallback
// flags: -O4,s

// Channel callback for sequence tracks: frees the channel when it
// finishes and unlinks it from the track's channel list.

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

extern void SND_FreeExChannel(SNDExChannel *chp);

void SndSeq_ChannelCallback(SNDExChannel *chp, int status, void *userData)
{
    SNDTrack *track = (SNDTrack *)userData;

    if (status == 1) {
        chp->prio = 0;
        SND_FreeExChannel(chp);
    }
    if (track->channelList == chp) {
        track->channelList = chp->nextLink;
    } else {
        SNDExChannel *p = track->channelList;
        while (p->nextLink) {
            if (p->nextLink == chp) {
                p->nextLink = chp->nextLink;
                return;
            }
            p = p->nextLink;
        }
    }
}
