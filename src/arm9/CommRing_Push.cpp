//cpp
// decomp: module=unk_autoload_0 addr=0x0232b794 name=CommRing_Push
#include "include/comm_ring.h"

#pragma thumb on

extern "C" {

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 saved);
void FUN_02337584(const void *src, void *dest, u32 size);
void DC_StoreRange(const void *start, u32 size);

BOOL CommRing_Push(CommIrqRing *ring, const void *src, u32 size)
{
    u32 saved = OS_DisableInterrupts();
    u16 next = (ring->tail + 1) & (ring->count - 1);

    if (next == ring->head) {
        OS_RestoreInterrupts(saved);
        return FALSE;
    }
    FUN_02337584(src, ring->data + ring->itemSize * ring->tail, size);
    DC_StoreRange(ring->data + ring->itemSize * ring->tail, size);
    ring->tail = next;
    OS_RestoreInterrupts(saved);
    return TRUE;
}

}
