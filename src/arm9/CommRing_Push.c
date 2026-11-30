// decomp: module=unk_autoload_0 addr=0x0232b794 name=CommRing_Push
#include "include/comm_ring.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"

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
