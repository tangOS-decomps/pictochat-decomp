// decomp: module=unk_autoload_0 addr=0x02323040 name=Melody_SetNoteWait
#include "include/melody.h"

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
