#ifndef COMM_STATE_H
#define COMM_STATE_H

#include "include/game_common.h"

/* Wireless session state at 0x023bd5e0; FUN_0232996c returns .state. */
typedef struct {
    u16 unk_0;
    u16 pad_2;
    void *unk_4;
    BOOL unk_8;
    void (*free)(void *block); /* 0x0c */
    u32 unk_10;
    s32 state;          /* 0x14 */
    s32 request;        /* 0x18 */
    void *(*alloc)(u32 size, u32 align); /* 0x1c */
    u32 unk_20;
} CommState;

extern CommState G_023bd5e0;

int FUN_0232996c(void);

#endif
