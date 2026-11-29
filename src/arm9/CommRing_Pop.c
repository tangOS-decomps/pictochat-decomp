// decomp: module=unk_autoload_0 addr=0x0232b7ec name=CommRing_Pop
#include "include/comm_ring.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on

BOOL CommRing_Pop(CommIrqRing *ring, void *dest, u32 size)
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

