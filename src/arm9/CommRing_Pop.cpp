//cpp
// decomp: module=unk_autoload_0 addr=0x0232b7ec name=CommRing_Pop
#include "include/comm_ring.h"

#pragma thumb on

extern "C" {

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 saved);
void FUN_02337584(const void *src, void *dest, u32 size);

BOOL CommRing_Pop(CommIrqRing *ring, void *dest, u32 size)
{
    u32 saved = OS_DisableInterrupts();

    if (ring->tail == ring->head) {
        OS_RestoreInterrupts(saved);
        return FALSE;
    }
    FUN_02337584(ring->data + ring->itemSize * ring->head, dest, size);
    ring->head = (ring->head + 1) & (ring->count - 1);
    OS_RestoreInterrupts(saved);
    return TRUE;
}

}
