// decomp: module=unk_autoload_0 addr=0x0232b834 name=CommRing_IsEmpty
#include "include/comm_state.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on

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

