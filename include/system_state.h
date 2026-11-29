#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include "include/game_common.h"

/* SystemState.flags as the bit tests read it. */
typedef struct {
    u32 unk_0 : 3;
    u32 unk_3 : 1;
    u32 unk_4 : 1;          /* 0x10: set by System_CheckBootButtons; then only the
                               user's chosen screen gets its backlight back */
    u32 unk_5 : 1;
    u32 unk_6 : 1;
    u32 unk_7 : 1;
    u32 unk_8 : 1;
    u32 unk_9 : 23;
} SystemFlags;

typedef struct {
    union {
        u32 flags;
        SystemFlags flagBits;
    };
    u32 frameCount;
} SystemState;

#ifdef __cplusplus
extern "C" {
#endif
SystemState *System_GetState(void);
#ifdef __cplusplus
}
#endif

#endif
