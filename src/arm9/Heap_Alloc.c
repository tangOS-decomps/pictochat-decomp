// decomp: module=unk_autoload_0 addr=0x023230cc name=Heap_Alloc
#include "include/game_heap.h"

#pragma optimize_for_size on

void *Heap_Alloc(u32 size)
{
    return NNS_FndAllocFromExpHeapEx(G_0238ef04.heap, size, 4);
}
