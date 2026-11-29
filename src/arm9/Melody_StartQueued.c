// decomp: module=unk_autoload_0 addr=0x02322e94 name=Melody_StartQueued
#include "include/melody.h"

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
