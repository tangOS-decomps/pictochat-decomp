// decomp: module=arm7 addr=0x022c8ea8 name=SndSeq_UpdateTrackChannels
// flags: -O4,s
#include "include/snd_exchannel_arm7.h"
#include "include/nitro/snd/snd.h"
#pragma thumb on

extern const short G_038043e0[128];     /* decibel-squared volume table */

extern void SND_ReleaseExChannel(SNDExChannel *chp);

/* Pushes the track's volume, pitch, pan and modulation onto its channels. */
void SndSeq_UpdateTrackChannels(SNDTrack *track, const SNDPlayer *player, int release)
{
    int vol;
    int fader;
    int pan;
    int pitch;
    SNDExChannel *chp;

    vol = G_038043e0[player->volume] + (G_038043e0[track->volume] + G_038043e0[track->volume2]);

    fader = track->extFader + player->extFader;

    pitch = track->pitchBend;
    pitch *= track->bendRange << 6;
    pitch >>= 7;
    pitch += track->extPitch;

    pan = track->pan;
    if (track->panRange != 127) {
        pan = (pan * track->panRange + 64) >> 7;
    }
    pan += track->extPan;

    if (vol < -0x8000) {
        vol = -0x8000;
    }
    if (fader < -0x8000) {
        fader = -0x8000;
    }
    if (pan < -128) {
        pan = -128;
    } else if (pan > 127) {
        pan = 127;
    }

    for (chp = track->channelList; chp != 0; chp = chp->nextLink) {
        chp->userDecay2 = (short)fader;
        if (chp->envStatus == SND_ENV_RELEASE) {
            continue;
        }
        chp->userDecay = (short)vol;
        chp->userPitch = (short)pitch;
        chp->userPan = (signed char)pan;
        chp->panRange = track->panRange;
        chp->lfo.param = track->mod;
        if (chp->length == 0 && release) {
            chp->prio = 1;
            SND_ReleaseExChannel(chp);
        }
    }
}
