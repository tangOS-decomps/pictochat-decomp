// decomp: module=unk_autoload_0 addr=0x0232b7ec name=CommRing_Pop
#include "include/comm_ring.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"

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
