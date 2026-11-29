#ifndef NITRO_OS_ALLOC_H
#define NITRO_OS_ALLOC_H

// NitroSDK os_alloc.c: the per-arena heap allocator. Only the ARM7 build
// carries a copy in this ROM. Every caller includes this header; do not
// re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/os_arena.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int OSHeapHandle;

// A block on a heap's free or allocated list. The 0x20-byte header in front of
// every allocation starts with one of these.
typedef struct Cell Cell;
struct Cell {
    Cell *prev;                 // 0x00
    Cell *next;                 // 0x04
    long size;                  // 0x08: bytes, header included
};

typedef struct HeapDesc {
    long size;                  // 0x00: -1 while the slot is unused
    Cell *free;                 // 0x04: address-ordered
    Cell *allocated;            // 0x08
} HeapDesc;

// Sits at the start of the arena given to OS_InitAlloc; the HeapDesc array
// follows it directly.
typedef struct OSHeapInfo {
    volatile OSHeapHandle currentHeap;  // 0x00
    int numHeaps;               // 0x04
    void *arenaStart;           // 0x08
    void *arenaEnd;             // 0x0c
    HeapDesc *heapArray;        // 0x10
} OSHeapInfo;

#define OSi_HEAP_HEADERSIZE 0x20
#define OSi_HEAP_ALIGNMENT 0x20
#define OSi_HEAP_MINOBJSIZE (OSi_HEAP_HEADERSIZE + OSi_HEAP_ALIGNMENT)

#ifdef SDK_ARM7
extern OSHeapInfo *G_03805168[OS_ARENA_MAX];
#define OSiHeapInfo G_03805168
#endif

// Free-list helpers (file statics in the SDK source).
Cell *DLExtract(Cell *list, Cell *cell);
Cell *DLInsert(Cell *list, Cell *cell);

void *OS_InitAlloc(OSArenaId id, void *arenaStart, void *arenaEnd, int maxHeaps);
OSHeapHandle OS_CreateHeap(OSArenaId id, void *start, void *end);
OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap);
void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size);
void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_ALLOC_H
