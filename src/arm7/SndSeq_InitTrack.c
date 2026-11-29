// decomp: module=arm7 addr=0x022c8cf0 name=SndSeq_InitTrack
// flags: -O4,s

// Resets a sequence track to its defaults.

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

typedef struct SNDSeqTrack {
    unsigned char activeFlag : 1;       /* +0x00 */
    unsigned char noteWait : 1;
    unsigned char muteFlag : 1;
    unsigned char tieFlag : 1;
    unsigned char noteFinishWait : 1;
    unsigned char portaFlag : 1;
    unsigned char cmpFlag : 1;
    unsigned char channelMaskFlag : 1;
    unsigned char panRange;             /* +0x01 */
    unsigned short prgNo;               /* +0x02 */
    unsigned char volume;               /* +0x04 */
    unsigned char volume2;              /* +0x05 */
    signed char pitchBend;              /* +0x06 */
    unsigned char bendRange;            /* +0x07 */
    signed char pan;                    /* +0x08 */
    signed char extPan;                 /* +0x09 */
    short extFader;                     /* +0x0a */
    short extPitch;                     /* +0x0c */
    unsigned char attack;               /* +0x0e */
    unsigned char decay;                /* +0x0f */
    unsigned char sustain;              /* +0x10 */
    unsigned char release;              /* +0x11 */
    unsigned char prio;                 /* +0x12 */
    signed char transpose;              /* +0x13 */
    unsigned char portaKey;             /* +0x14 */
    unsigned char portaTime;            /* +0x15 */
    short sweepPitch;                   /* +0x16 */
    SNDLfoParam mod;                    /* +0x18 */
    unsigned short channelMask;         /* +0x1e */
    int wait;                           /* +0x20 */
    const unsigned char *base;          /* +0x24 */
    const unsigned char *cur;           /* +0x28 */
    const unsigned char *posCallStack[3]; /* +0x2c */
    unsigned char loopCount[3];         /* +0x38 */
    unsigned char callStackDepth;       /* +0x3b */
    SNDExChannel *channelList;          /* +0x3c */
} SNDSeqTrack;

extern void SND_InitLfoParam(SNDLfoParam *param);

void SndSeq_InitTrack(SNDSeqTrack *track)
{
    track->base = 0;
    track->cur = 0;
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
    track->channelList = 0;
}
