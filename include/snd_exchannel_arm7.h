// Sound extended-channel state of the ARM7 NitroSDK sound driver.
#ifndef SND_EXCHANNEL_ARM7_H
#define SND_EXCHANNEL_ARM7_H

typedef struct SNDLfoParam {
    unsigned char target;
    unsigned char speed;
    unsigned char depth;
    unsigned char range;
    unsigned short delay;
} SNDLfoParam;

typedef struct SNDLfo {
    SNDLfoParam param;
    unsigned short delayCounter;
    unsigned short counter;
} SNDLfo;

typedef struct SNDWaveParam {
    unsigned char format;
    unsigned char loopEnable;
    unsigned short rate;
    unsigned short timer;
    unsigned short loopStart;
    unsigned int loopLen;
} SNDWaveParam;

struct SNDExChannel;
typedef void (*SNDExChannelCallback)(struct SNDExChannel *chp, int status, void *userData);

typedef struct SNDExChannel {
    unsigned char myNo;                 /* +0x00 */
    unsigned char type;                 /* +0x01 */
    unsigned char envStatus;            /* +0x02 */
    unsigned char activeFlag : 1;       /* +0x03 */
    unsigned char startFlag : 1;
    unsigned char autoSweep : 1;
    unsigned char syncFlag : 5;
    unsigned char panRange;             /* +0x04 */
    unsigned char originalKey;          /* +0x05 */
    short userDecay2;                   /* +0x06 */
    unsigned char key;                  /* +0x08 */
    unsigned char velocity;             /* +0x09 */
    signed char initPan;                /* +0x0a */
    signed char userPan;                /* +0x0b */
    short userDecay;                    /* +0x0c */
    short userPitch;                    /* +0x0e */
    int envDecay;                       /* +0x10 */
    int sweepCounter;                   /* +0x14 */
    int sweepLength;                    /* +0x18 */
    unsigned char attack;               /* +0x1c */
    unsigned char sustain;              /* +0x1d */
    unsigned short decay;               /* +0x1e */
    unsigned short release;             /* +0x20 */
    unsigned char prio;                 /* +0x22 */
    unsigned char pan;                  /* +0x23 */
    unsigned short volume;              /* +0x24 */
    unsigned short timer;               /* +0x26 */
    SNDLfo lfo;                         /* +0x28 */
    short sweepPitch;                   /* +0x32 */
    int length;                         /* +0x34 */
    SNDWaveParam wave;                  /* +0x38 */
    const void *data;                   /* +0x44 */
    SNDExChannelCallback callback;      /* +0x48 */
    void *callbackData;                 /* +0x4c */
    struct SNDExChannel *nextLink;      /* +0x50 */
} SNDExChannel;

/* Sequence track and player, only the fields this code has needed so far. */
typedef struct SNDTrack {
    unsigned char flags;                /* +0x00 */
    unsigned char panRange;             /* +0x01 */
    unsigned char unk02[2];
    unsigned char volume;               /* +0x04 */
    unsigned char volume2;              /* +0x05 */
    signed char pitchBend;              /* +0x06 */
    unsigned char bendRange;            /* +0x07 */
    signed char pan;                    /* +0x08 */
    signed char extPan;                 /* +0x09 */
    short extFader;                     /* +0x0a */
    short extPitch;                     /* +0x0c */
    unsigned char unk0e[0x0a];
    SNDLfoParam mod;                    /* +0x18 */
    unsigned char unk1e[0x1e];
    SNDExChannel *channelList;          /* +0x3c */
} SNDTrack;

typedef struct SNDPlayer {
    unsigned char unk00[5];
    unsigned char volume;               /* +0x05 */
    short extFader;                     /* +0x06 */
} SNDPlayer;

#define SND_ENV_RELEASE                 3

#define SND_CHANNEL_NUM                 16
#define SND_EX_CHANNEL_CALLBACK_DROP    0
#define SND_EX_CHANNEL_SYNC_STOP        2
#define SND_DEFAULT_KEY                 60

#endif
