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
void *FUN_0232e5a0(void *start, u32 size, u16 options);
void FUN_0232e5c0(void *heap);
void *FUN_0232e5c8(void *heap, u32 size, int alignment);

void FUN_0232308c(void);
void FUN_023230b0(void);
void *FUN_023230cc(u32 size);
#ifdef __cplusplus
}
#endif

#endif
