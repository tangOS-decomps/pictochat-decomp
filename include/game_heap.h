#ifndef GAME_HEAP_H
#define GAME_HEAP_H

#include "include/game_common.h"
#include "include/nns_fnd.h"

#define GAME_HEAP_START ((void *)0x02004000)
#define GAME_HEAP_SIZE  0x17C000

typedef struct {
    u32 unk_0;
    NNSFndHeapHandle heap;  /* expanded heap over GAME_HEAP_START */
} GameHeap;

extern GameHeap G_0238ef04;

#ifdef __cplusplus
extern "C" {
#endif
void Heap_Init(void);
void Heap_Destroy(void);
void *Heap_Alloc(u32 size);
void *Heap_AllocAligned(u32 size, int alignment);
void Heap_Free(void *block);
#ifdef __cplusplus
}
#endif

#endif
