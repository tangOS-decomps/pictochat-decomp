#ifndef NITRO_OS_ARENA_H
#define NITRO_OS_ARENA_H

// NitroSDK os/arena: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/os_arena.h"

#ifdef __cplusplus
extern "C" {
#endif

void * OS_AllocFromHeap(int arena, int which, int size);
void OS_FreeToHeap(int id, int heap, void *ptr);
void * OS_GetInitArenaHi(OSArenaId id);
void * OS_GetInitArenaLo(OSArenaId id);
void OS_InitArena(void);
void OS_InitArenaEx(void);
void OSi_InitArenaRange(int id);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_ARENA_H
