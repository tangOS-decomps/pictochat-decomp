// decomp: module=unk_autoload_0 addr=0x0232308c name=Heap_Init
#include "include/game_heap.h"

#pragma optimize_for_size on

void Heap_Init(void)
{
    if (G_0238ef04.heap == NULL)
        G_0238ef04.heap = NNS_FndCreateExpHeapEx(GAME_HEAP_START, GAME_HEAP_SIZE, 0);
}
