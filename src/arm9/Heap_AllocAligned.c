// decomp: module=unk_autoload_0 addr=0x023230e0 name=Heap_AllocAligned
#include "include/game_heap.h"

void *Heap_AllocAligned(u32 size, int alignment)
{
    return NNS_FndAllocFromExpHeapEx(G_0238ef04.heap, size, alignment);
}
