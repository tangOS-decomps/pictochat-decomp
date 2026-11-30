// decomp: module=arm7 addr=0x022c8cf0 name=SndSeq_InitTrack
// flags: -O4,s

// Resets a sequence track to its defaults.

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SndSeq_InitTrack(SNDTrack *track)
{
    track->base = NULL;
    track->cur = NULL;
    track->noteWait = 1;
    track->muteFlag = 0;
    track->tieFlag = 0;
    track->noteFinishWait = 0;
    track->portaFlag = 0;
    track->cmpFlag = 1;
    track->channelMaskFlag = 0;
    track->callStackDepth = 0;
    track->prgNo = 0;
    track->prio = 64;
    track->volume = 127;
    track->volume2 = 127;
    track->extFader = 0;
    track->pan = 0;
    track->extPan = 0;
    track->pitchBend = 0;
    track->extPitch = 0;
    track->attack = 255;
    track->decay = 255;
    track->sustain = 255;
    track->release = 255;
    track->panRange = 127;
    track->bendRange = 2;
    track->portaKey = 60;
    track->portaTime = 0;
    track->sweepPitch = 0;
    track->transpose = 0;
    track->channelMask = 0xffff;
    SND_InitLfoParam(&track->mod);
    track->wait = 0;
    track->channelList = NULL;
}
