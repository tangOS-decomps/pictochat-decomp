#include "include/comm_ring.h"

void CommRing_Clear(CommRing *ring)
{
    ring->head = 0;
    ring->tail = 0;
}
