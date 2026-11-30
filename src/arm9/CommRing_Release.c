// decomp: module=unk_autoload_0 addr=0x0232b778 name=CommRing_Release
#include "include/comm_ring.h"
#include "include/comm_state.h"

void CommRing_Release(CommRing *ring)
{
    if (CommFree_023bd5ec != NULL) {
        CommFree_023bd5ec(ring->data);
    }
    ring->data = NULL;
}
