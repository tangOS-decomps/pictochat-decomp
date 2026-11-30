#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include "include/game_common.h"

/* SystemState.flags as the bit tests read it. */
typedef struct {
    u32 unk_0 : 3;
    u32 noHoldBCheck : 1;       /* 0x08: auto-boot skips the hold-B test */
    u32 userScreenOnly : 1;     /* 0x10: set by System_CheckBootButtons; then only the
                                   user's chosen screen gets its backlight back */
    u32 unk_5 : 1;
    u32 noBootButtonCheck : 1;  /* 0x40: System_CheckBootButtons does nothing */
    u32 unk_7 : 1;
    u32 exitComboEnabled : 1;   /* 0x100: holding SYSTEM_EXIT_COMBO at boot sets userScreenOnly */
    u32 unk_9 : 23;
} SystemFlags;

#define SYSTEM_FLAG_USER_SCREEN_ONLY 0x10

typedef struct {
    union {
        u32 flags;
        SystemFlags flagBits;
    };
    u32 frameCount;
} SystemState;

extern SystemState G_0238e1dc;

#ifdef __cplusplus
extern "C" {
#endif
SystemState *System_GetState(void);
#ifdef __cplusplus
}
#endif

#endif
