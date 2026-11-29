// The ARM7 sequence player table (16 players at 0x03805d7c) as the player-level
// routines see it.
#ifndef SND_SEQ_PLAYER_ARM7_H
#define SND_SEQ_PLAYER_ARM7_H

typedef struct SNDSeqPlayer {
    unsigned char activeFlag : 1;       /* +0x00 */
    unsigned char preparedFlag : 1;
    unsigned char pauseFlag : 1;
    unsigned char pad : 5;
    unsigned char myNo;                 /* +0x01 */
    unsigned char unk02[2];
    unsigned char prio;                 /* +0x04 */
    unsigned char volume;               /* +0x05 */
    short extFader;                     /* +0x06 */
    unsigned char tracks[16];           /* +0x08 */
    unsigned short tempo;               /* +0x18 */
    unsigned short tempoRatio;          /* +0x1a */
    unsigned short tempoCounter;        /* +0x1c */
    unsigned char unk1e[2];
    void *bank;                         /* +0x20 */
} SNDSeqPlayer;

typedef struct SNDSharedWork {
    unsigned int finishCommandTag;      /* +0x00 */
    unsigned int playerStatus;          /* +0x04 */
} SNDSharedWork;

extern SNDSeqPlayer G_03805d7c[16];
extern SNDSharedWork *G_03805838;

#endif
