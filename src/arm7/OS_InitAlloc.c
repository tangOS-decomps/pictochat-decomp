// decomp: module=arm7 addr=0x022c5e30 name=OS_InitAlloc
// flags: -O4,s -noThumb
//
// Puts the heap table for arena `id` at the start of the arena: the HeapDesc
// array sits right behind the OSHeapInfo header, every slot is stamped unused,
// and the space after the array (rounded up to 32 bytes) becomes the arena
// start that OS_CreateHeap carves heaps from. Returns that start.
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/alloc.h"

void *OS_InitAlloc(OSArenaId id, void *arenaStart, void *arenaEnd, int maxHeaps)
{
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *heapInfo;
    u32 arraySize;
    OSHeapHandle i;

    OSiHeapInfo[id] = arenaStart;
    heapInfo = (OSHeapInfo *)arenaStart;
    heapInfo->heapArray = (HeapDesc *)(heapInfo + 1);
    arraySize = sizeof(HeapDesc) * maxHeaps;
    heapInfo->numHeaps = maxHeaps;
    for (i = 0; i < heapInfo->numHeaps; i++) {
        HeapDesc *hd = &heapInfo->heapArray[i];
        hd->size = -1;
        hd->allocated = NULL;
        hd->free = NULL;
    }
    heapInfo->currentHeap = -1;
    heapInfo->arenaStart = (void *)(((u32)heapInfo->heapArray + arraySize + (OSi_HEAP_ALIGNMENT - 1)) & ~(OSi_HEAP_ALIGNMENT - 1));
    heapInfo->arenaEnd = (void *)((u32)arenaEnd & ~(OSi_HEAP_ALIGNMENT - 1));
    OS_RestoreInterrupts(enabled);
    return heapInfo->arenaStart;
}
