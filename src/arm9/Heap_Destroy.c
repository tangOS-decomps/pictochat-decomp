// decomp: module=unk_autoload_0 addr=0x023230b0 name=Heap_Destroy
#include "include/game_heap.h"

#pragma optimize_for_size on

void Heap_Destroy(void)
{
    if (G_0238ef04.heap != NULL) {
        NNS_FndDestroyExpHeap(G_0238ef04.heap);
        G_0238ef04.heap = NULL;
    }
}
