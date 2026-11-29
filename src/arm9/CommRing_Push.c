// decomp: module=unk_autoload_0 addr=0x0232b794 name=CommRing_Push
#include "include/comm_ring.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on

BOOL CommRing_Push(CommIrqRing *ring, const void *src, u32 size)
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

