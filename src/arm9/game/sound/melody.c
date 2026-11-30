// flags: -O4,p
#include "include/melody.h"

#pragma push
#pragma optimize_for_size on

void Melody_Init(void)
{
    u8 i;

    G_0238ee3c.pending = &G_0233ae70;
    for (i = 0; i < MELODY_NUM_PLAYERS; i++) {
        MelodyPlayer *player = &G_0238ee44[i];

        NNS_SndHandleInit(&player->soundHandle);
        player->startTime = 0;
        Melody_Clear(&player->melody, MELODY_MAX_NOTES);
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Melody_Clear(Melody *melody, int length)
{
    int i;
    int j;
    u8 *header = &melody->type;

    header[0] = MELODY_TYPE_EMPTY;
    for (i = 1; i < 6u; i++)
        header[i] = 0;

    if (length > MELODY_MAX_NOTES)
        length = MELODY_MAX_NOTES;
    for (j = 0; j < length; j++)
        melody->notes[j] = MELODY_NOTE_BLANK;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Melody_Queue(const Melody *melody)
{
    if (melody->type == MELODY_TYPE_DEFAULT) {
        G_0238ee3c.pending = &G_0233ae70;
        return;
    }
    if (Melody_GetLength(melody))
        G_0238ee3c.pending = melody;
    else
        G_0238ee3c.pending = NULL;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

int Melody_GetLength(const Melody *melody)
{
    u8 length = 0;
    u8 i;

    if (melody->noteLength == 0 || melody->noteLength > 48)
        return 0;

    do {
        if (melody->notes[length++] == MELODY_NOTE_END)
            break;
    } while (length < MELODY_MAX_NOTES + 1);

    for (i = 0; i < length; i++) {
        if (melody->notes[i] >= MELODY_NOTE_BLANK + 1)
            return 0;
    }
    if (length >= MELODY_MAX_NOTES + 1)
        length = 0;
    return length;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Melody_StartQueued(void)
{
    MelodyPlayer *player;
    u8 i;
    u8 oldest;
    u32 oldestTime;

    if (G_0238ee3c.pending == NULL)
        return;

    i = 0;
    oldest = 0;
    oldestTime = (u32)-1;
    for (; i < MELODY_NUM_PLAYERS; i++) {
        player = &G_0238ee44[i];
        if (!player->playing)
            break;
        if (oldestTime > player->startTime) {
            oldestTime = player->startTime;
            oldest = i;
        }
    }
    if (i == MELODY_NUM_PLAYERS)
        i = oldest;

    player = &G_0238ee44[i];
    player->playing = TRUE;
    player->wait = 0;
    player->position = 0;
    player->wobblePhase = (G_0238ee3c.time & 15) + 3;
    player->startTime = G_0238ee3c.time;
    player->melody = *G_0238ee3c.pending;
    G_0238ee3c.pending = NULL;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Melody_Update(void)
{
    u8 i;

    for (i = 0; i < MELODY_NUM_PLAYERS; i++) {
        s8 note;
        MelodyPlayer *player = &G_0238ee44[i];

        if (!player->playing)
            continue;
        if (player->wait == 0) {
            if (player->position == 0)
                player->noteLength = player->melody.noteLength;
            if (player->position >= MELODY_MAX_NOTES + 1)
                note = MELODY_NOTE_END;
            else
                note = (s8)player->melody.notes[player->position++];

            if (note <= MELODY_NOTE_HIGHEST) {
                Melody_SetNoteWait(i);
                NNS_SndPlayerStopSeq(&player->soundHandle, 0);
                NNS_SndArcPlayerStartSeqArcEx(&player->soundHandle, i, 0, 0x60, 0, 0);
                if (player->melody.flags & MELODY_FLAG_WOBBLE) {
                    s8 offset = (s8)((G_0238ee3c.time % player->wobblePhase & 3) - 2);

                    player->wobblePhase++;
                    note = (s8)(note + offset);
                    if (note < 0)
                        note = 0;
                    else if (note > MELODY_NOTE_HIGHEST)
                        note = MELODY_NOTE_HIGHEST;
                }
                NNS_SndPlayerSetTrackPitch(&player->soundHandle, 1, note << 6);
                if (player->melody.flags & MELODY_FLAG_PAN)
                    NNS_SndPlayerSetTrackPan(&player->soundHandle, 1, 0x28);
            } else if (note == MELODY_NOTE_STOP) {
                Melody_SetNoteWait(i);
                NNS_SndPlayerStopSeq(&player->soundHandle, 0);
            } else if (note == MELODY_NOTE_REST) {
                Melody_SetNoteWait(i);
            } else if (note == MELODY_NOTE_END) {
                player->playing = FALSE;
                NNS_SndPlayerStopSeq(&player->soundHandle, 0);
            }
        } else {
            player->wait--;
        }
    }
    G_0238ee3c.time++;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Melody_SetNoteWait(int index)
{
    MelodyPlayer *player = &G_0238ee44[index];
    u16 length = player->noteLength;

    if (player->melody.flags & MELODY_FLAG_SWING) {
        if (player->position % 2 != 0)
            player->wait = length + length / 3;
        else
            player->wait = length - length / 3;
    } else {
        player->wait = length;
    }
}
#pragma pop
