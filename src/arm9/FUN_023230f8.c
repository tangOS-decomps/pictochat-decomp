// decomp: module=unk_autoload_0 addr=0x023230f8 name=FUN_023230f8
#include "include/game_heap.h"

extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void FUN_023230f8(void *block)
{
    if (block != NULL) {
        NNS_FndFreeToExpHeap(G_0238ef04.heap, block);
    }
}
