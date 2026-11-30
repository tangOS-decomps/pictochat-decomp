#ifndef NITRO_OS_ARENA_H
#define NITRO_OS_ARENA_H

// NitroSDK os_arena: the memory arenas (main RAM, ITCM, DTCM, shared and
// work RAM) and their low and high bounds.

#include "include/nds/types.h"
#include "include/os_arena.h"
#include "include/nitro/os/alloc.h"

#ifdef __cplusplus
extern "C" {
#endif

void *OS_GetInitArenaHi(OSArenaId id);
void *OS_GetInitArenaLo(OSArenaId id);
void OS_InitArena(void);
void OS_InitArenaEx(void);
void OSi_InitArenaRange(int id);

void OS_SetArenaHi(OSArenaId id, void *newHi);
void OS_SetArenaLo(OSArenaId id, void *newLo);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_ARENA_H
