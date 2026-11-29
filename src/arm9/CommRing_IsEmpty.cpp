//cpp
// decomp: module=unk_autoload_0 addr=0x0232b834 name=CommRing_IsEmpty
#include "include/comm_state.h"

#pragma thumb on

namespace IRQ {
u32 Disable();
void Restore(u32 saved);
}

extern "C" {

BOOL CommRing_IsEmpty(CommRing *ring)
{
    u32 saved = IRQ::Disable();
    BOOL empty;

    if (ring->head == ring->tail) {
        empty = TRUE;
    } else {
        empty = FALSE;
    }
    IRQ::Restore(saved);
    return empty;
}

}
