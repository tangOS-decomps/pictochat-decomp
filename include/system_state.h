#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include "include/game_common.h"

typedef struct {
    u32 flags;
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
