// decomp: module=unk_autoload_0 addr=0x02322f1c name=Melody_Update
#include "include/melody.h"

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
