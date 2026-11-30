#ifndef MELODY_H
#define MELODY_H

#include "include/game_common.h"
#include "include/nns_snd.h"
#include "include/nns_sndarc.h"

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
    NNSSndHandle soundHandle;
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

extern const Melody G_0233ae70;    /* the default melody */
/* Melodies a drawing carries when it is sent while holding L and up, left,
   down or right (Comm_SendDrawing). */
extern const Melody G_0233ae8c;
extern const Melody G_0233aea6;
extern const Melody G_0233aec0;
extern const Melody G_0233aeda;
extern MelodyQueue G_0238ee3c;
extern MelodyPlayer G_0238ee44[MELODY_NUM_PLAYERS];
/* The chat screen's melody buffer: a received or composed melody is copied here and queued. */
extern Melody G_0239fe4c;

#ifdef __cplusplus
extern "C" {
#endif
void Melody_Init(void);
void Melody_Clear(Melody *melody, int length);
void Melody_Queue(const Melody *melody);
int Melody_GetLength(const Melody *melody);
void Melody_StartQueued(void);
void Melody_Update(void);
void Melody_SetNoteWait(int index);
void ChatSound_Init(void);
void ChatSound_PlayMelody(const Melody *melody);
#ifdef __cplusplus
}
#endif

#endif
