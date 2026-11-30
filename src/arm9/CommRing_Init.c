// decomp: module=unk_autoload_0 addr=0x0232b74c name=CommRing_Init
#include "include/comm_ring.h"
#include "include/comm_state.h"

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
