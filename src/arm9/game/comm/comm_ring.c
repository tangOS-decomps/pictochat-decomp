// flags: -O4,p
#include "include/comm_ring.h"
#include "include/comm_state.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"

void CommRing_Init(CommRing *ring, u32 itemSize, u16 count)
{
    if (CommAlloc_023bd5fc != NULL) {
        ring->data = (u8 *)CommAlloc_023bd5fc(count * itemSize, 4);
    }
    ring->head = 0;
    ring->tail = 0;
    ring->itemSize = itemSize;
    ring->count = count;
}

void CommRing_Release(CommRing *ring)
{
    if (CommFree_023bd5ec != NULL) {
        CommFree_023bd5ec(ring->data);
    }
    ring->data = NULL;
}

/* Copies one item into the slot at tail and flushes it from the data cache,
   so the WM library sees it. Returns FALSE when the ring is full. */
BOOL CommRing_Push(CommRing *ring, const void *src, u32 size)
{
    u32 saved = OS_DisableInterrupts();
    u16 next = (ring->tail + 1) & (ring->count - 1);

    if (next == ring->head) {
        OS_RestoreInterrupts(saved);
        return FALSE;
    }
    MI_CpuCopy8(src, ring->data + ring->itemSize * ring->tail, size);
    DC_StoreRange(ring->data + ring->itemSize * ring->tail, size);
    ring->tail = next;
    OS_RestoreInterrupts(saved);
    return TRUE;
}

/* Copies the item at head out to dest. Returns FALSE when the ring is empty. */
BOOL CommRing_Pop(CommRing *ring, void *dest, u32 size)
{
    u32 saved = OS_DisableInterrupts();

    if (ring->tail == ring->head) {
        OS_RestoreInterrupts(saved);
        return FALSE;
    }
    MI_CpuCopy8(ring->data + ring->itemSize * ring->head, dest, size);
    ring->head = (ring->head + 1) & (ring->count - 1);
    OS_RestoreInterrupts(saved);
    return TRUE;
}

BOOL CommRing_IsEmpty(CommRing *ring)
{
    u32 saved = OS_DisableInterrupts();
    BOOL empty;

    if (ring->head == ring->tail) {
        empty = TRUE;
    } else {
        empty = FALSE;
    }
    OS_RestoreInterrupts(saved);
    return empty;
}

void CommRing_Clear(CommRing *ring)
{
    ring->head = 0;
    ring->tail = 0;
}
