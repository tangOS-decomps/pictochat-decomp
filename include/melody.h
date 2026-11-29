#ifndef MELODY_H
#define MELODY_H

#include "include/game_common.h"

#define MELODY_MAX_NOTES   16
#define MELODY_NUM_PLAYERS 4

/* Note values: 0..24 are pitches, the rest are control codes. */
#define MELODY_NOTE_HIGHEST 24
#define MELODY_NOTE_REST    25
#define MELODY_NOTE_STOP    26
#define MELODY_NOTE_END     27
#define MELODY_NOTE_BLANK   28

#define MELODY_TYPE_DEFAULT 1
#define MELODY_TYPE_EMPTY   10

#define MELODY_FLAG_WOBBLE 1
#define MELODY_FLAG_SWING  2
#define MELODY_FLAG_PAN    4

typedef struct {
    u8 type;
    u8 noteLength;
    u8 unk_2;
    u8 unk_3;
    u8 flags;
    u8 unk_5;
    u8 notes[20];
} Melody;

typedef struct {
    u32 soundHandle;
    Melody melody;
    u32 startTime;
    BOOL playing;
    u16 wait;
    u16 noteLength;
    u8 position;
    u8 wobblePhase;
} MelodyPlayer;

typedef struct {
    const Melody *pending;
    u32 time;
} MelodyQueue;

extern const Melody G_0233ae70;
extern MelodyQueue G_0238ee3c;
extern MelodyPlayer G_0238ee44[MELODY_NUM_PLAYERS];

#ifdef __cplusplus
extern "C" {
#endif
void NNS_SndHandleInit(u32 *handle);
void NNS_SndPlayerStopSeq(u32 *handle, int fadeFrames);
void NNS_SndPlayerSetTrackPitch(u32 *handle, int trackMask, int pitch);
void NNS_SndPlayerSetTrackPan(u32 *handle, int trackMask, int pan);
void NNS_SndArcPlayerStartSeqArcEx(u32 *handle, int player, int bank, int priority, int unk_4, int unk_5);

void Melody_Init(void);
void Melody_Clear(Melody *melody, int length);
void Melody_Queue(const Melody *melody);
int Melody_GetLength(const Melody *melody);
void Melody_StartQueued(void);
void Melody_Update(void);
void Melody_SetNoteWait(int index);
#ifdef __cplusplus
}
#endif

#endif
