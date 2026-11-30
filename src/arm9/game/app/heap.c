// flags: -O4,p
#include "include/game_heap.h"

#pragma push
#pragma optimize_for_size on

void Heap_Init(void)
{
    if (G_0238ef04.heap == NULL)
        G_0238ef04.heap = NNS_FndCreateExpHeapEx(GAME_HEAP_START, GAME_HEAP_SIZE, 0);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Heap_Destroy(void)
{
    if (G_0238ef04.heap != NULL) {
        NNS_FndDestroyExpHeap(G_0238ef04.heap);
        G_0238ef04.heap = NULL;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void *Heap_Alloc(u32 size)
{
    return NNS_FndAllocFromExpHeapEx(G_0238ef04.heap, size, 4);
}
#pragma pop

void *Heap_AllocAligned(u32 size, int alignment)
{
    return NNS_FndAllocFromExpHeapEx(G_0238ef04.heap, size, alignment);
}

void Heap_Free(void *block)
{
    if (block != NULL) {
        NNS_FndFreeToExpHeap(G_0238ef04.heap, block);
    }
}
