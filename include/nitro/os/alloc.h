#ifndef NITRO_OS_ALLOC_H
#define NITRO_OS_ALLOC_H

// NitroSDK os_alloc: heaps carved out of an arena, each with its own free and
// allocated block lists. Only the ARM7 build carries a copy in this ROM.

#include "include/nds/types.h"
#include "include/os_alloc.h"

#ifdef __cplusplus
extern "C" {
#endif

void *OS_InitAlloc(OSArenaId id, void *arenaStart, void *arenaEnd, int maxHeaps);
OSHeapHandle OS_CreateHeap(OSArenaId id, void *start, void *end);
OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap);
void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size);
void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_ALLOC_H
