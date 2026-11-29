#ifndef GAME_HEAP_H
#define GAME_HEAP_H

#include "include/game_common.h"

#define GAME_HEAP_START ((void *)0x02004000)
#define GAME_HEAP_SIZE  0x17C000

typedef struct {
    u32 unk_0;
    void *heap;
} GameHeap;

extern GameHeap G_0238ef04;

#ifdef __cplusplus
extern "C" {
#endif
/* Expanded-heap create, destroy and aligned allocate. */
void *NNS_FndCreateExpHeapEx(void *start, u32 size, u16 options);
void NNS_FndDestroyExpHeap(void *heap);
void *NNS_FndAllocFromExpHeapEx(void *heap, u32 size, int alignment);

void Heap_Init(void);
void Heap_Destroy(void);
void *Heap_Alloc(u32 size);
#ifdef __cplusplus
}
#endif

#endif
