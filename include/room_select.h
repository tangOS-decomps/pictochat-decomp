#ifndef ROOM_SELECT_H
#define ROOM_SELECT_H

#include "include/game_common.h"

typedef enum {
    ROOM_SELECT_STATE_0,
    ROOM_SELECT_STATE_1,
    ROOM_SELECT_STATE_FULL,
    ROOM_SELECT_STATE_FAILED,
    ROOM_SELECT_STATE_REJECTED
} RoomSelectState;

typedef struct {
    u8 unk_0[0x10];
    s32 unk_10;
    s32 fadeStep;
    s32 unk_18;
    u8 unk_1c[0x10];
    s32 state;
    u32 unk_30;
    s32 unk_34;
} RoomSelect;

extern RoomSelect G_0239be54;

#endif
