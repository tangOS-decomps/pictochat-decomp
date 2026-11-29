#ifndef COMM_RING_H
#define COMM_RING_H

#include "include/game_common.h"

/* CommRing as the push/pop code sees it: every field is re-read, since the
   rings are shared with interrupt-time callbacks. Same layout as CommRing. */
typedef struct {
    u8 *data;
    volatile u32 itemSize;
    volatile u16 head;  /* next item to read */
    volatile u16 tail;  /* next slot to write */
    u16 count;          /* power of two */
} CommIrqRing;

#endif
