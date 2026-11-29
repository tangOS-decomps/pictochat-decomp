// decomp: module=unk_autoload_0 addr=0x023230f8 name=Heap_Free
#include "include/game_heap.h"

extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void Heap_Free(void *block)
{
    if (block != NULL) {
        NNS_FndFreeToExpHeap(G_0238ef04.heap, block);
    }
}
