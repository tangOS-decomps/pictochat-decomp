// decomp: module=arm7 addr=0x022c5ed8 name=OS_CreateHeap
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"

// Carves a heap out of [start, end) (rounded in to 32 bytes) in the first unused
// slot of the arena's heap table. Returns the handle, or -1 when no slot is free.

#include "include/nitro/os/alloc.h"

OSHeapHandle OS_CreateHeap(OSArenaId id, void *start, void *end)
{
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *heapInfo = OSiHeapInfo[id];
    OSHeapHandle heap;
    HeapDesc *hd;
    Cell *cell;

    start = (void *)(((u32)start + (OSi_HEAP_ALIGNMENT - 1)) & ~(OSi_HEAP_ALIGNMENT - 1));
    end = (void *)((u32)end & ~(OSi_HEAP_ALIGNMENT - 1));
    for (heap = 0; heap < heapInfo->numHeaps; heap++) {
        hd = &heapInfo->heapArray[heap];
        if (hd->size < 0) {
            hd->size = (char *)end - (char *)start;
            cell = (Cell *)start;
            cell->prev = NULL;
            cell->next = NULL;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = NULL;
            OS_RestoreInterrupts(enabled);
            return heap;
        }
    }
    OS_RestoreInterrupts(enabled);
    return -1;
}
