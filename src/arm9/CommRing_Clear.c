// decomp: module=unk_autoload_0 addr=0x0232b854 name=CommRing_Clear
#include "include/comm_ring.h"

void CommRing_Clear(CommRing *ring)
{
    ring->head = 0;
    ring->tail = 0;
}
