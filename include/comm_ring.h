#ifndef COMM_RING_H
#define COMM_RING_H

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Ring buffer of fixed-size items used by the Comm layer (port messages,
   data chunks, the send queue). Thread code and the WM callbacks, which run
   at interrupt time, both push and pop, so itemSize, head and tail are
   re-read on every access. count must be a power of two. */
typedef struct CommRing {
    u8 *data;               /* count * itemSize bytes from the Comm allocator */
    volatile u32 itemSize;
    volatile u16 head;      /* next item to read */
    volatile u16 tail;      /* next slot to write */
    u16 count;
} CommRing;

void CommRing_Init(CommRing *ring, u32 itemSize, u16 count);
void CommRing_Release(CommRing *ring);
BOOL CommRing_Push(CommRing *ring, const void *src, u32 size);
BOOL CommRing_Pop(CommRing *ring, void *dest, u32 size);
BOOL CommRing_IsEmpty(CommRing *ring);
void CommRing_Clear(CommRing *ring);

#ifdef __cplusplus
}
#endif

#endif
