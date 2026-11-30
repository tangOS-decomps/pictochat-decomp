#include "include/game_heap.h"

void Heap_Free(void *block)
{
    if (block != NULL) {
        NNS_FndFreeToExpHeap(G_0238ef04.heap, block);
    }
}
