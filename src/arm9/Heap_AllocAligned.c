#include "include/game_heap.h"

void *Heap_AllocAligned(u32 size, int alignment)
{
    return NNS_FndAllocFromExpHeapEx(G_0238ef04.heap, size, alignment);
}
