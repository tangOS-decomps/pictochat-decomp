// decomp: module=unk_autoload_0 addr=0x02322db4 name=Melody_Init
#include "include/melody.h"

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
