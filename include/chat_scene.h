#ifndef CHAT_SCENE_H
#define CHAT_SCENE_H

#include "include/game_common.h"

/* State of the chat room screen at 0x0239c914. */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 clockTick;      /* 0x08: set once every CLOCK_TICK_FRAMES frames */
    u32 unk_c;
    u32 unk_10;
    u32 unk_14;
} ChatScene;

#define CLOCK_TICK_FRAMES 20

extern ChatScene G_0239c914;

#endif
