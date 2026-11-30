// decomp: module=arm7 addr=0x022c5c80 name=OS_AllocFromHeap
// flags: -O4,s -noThumb
//
// Allocator: rounds the request up to a 0x20-aligned size plus a 0x20 header,
// walks the arena's free list for the first block that fits, and either unlinks
// the block whole (when the leftover is under 0x40) or splits it in place. The
// block is then pushed onto the in-use list and its payload address returned.
// Interrupts stay masked across the whole search via the OS_DisableInterrupts /
// OS_RestoreInterrupts pair, whose state rides in r0 on the arena-missing path.
#include "include/nitro/os/alloc.h"
#include "include/nitro/os/interrupt.h"

void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size)
{
    OSHeapInfo *heapInfo;
    HeapDesc *hd;
    Cell *cell;
    Cell *newCell;
    Cell *next;
    u32 leftoverSize;
    u32 enabled;

    enabled = OS_DisableInterrupts();
    heapInfo = OSiHeapInfo[id];

    if (heapInfo == NULL) {
        OS_RestoreInterrupts(enabled);
        return NULL;
    }

    if (heap < 0)
        heap = heapInfo->currentHeap;

    hd = &heapInfo->heapArray[heap];
    cell = hd->free;
    size = (size + OSi_HEAP_HEADERSIZE + (OSi_HEAP_ALIGNMENT - 1)) & ~(OSi_HEAP_ALIGNMENT - 1);

    while (cell != NULL) {
        if ((long)size <= cell->size)
            break;
        cell = cell->next;
    }

    if (cell == NULL) {
        OS_RestoreInterrupts(enabled);
        return NULL;
    }

    leftoverSize = cell->size - size;
    if (leftoverSize < OSi_HEAP_MINOBJSIZE) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = size;
        newCell = (Cell *)((char *)cell + size);
        newCell->size = leftoverSize;
        newCell->prev = cell->prev;
        next = cell->next;
        newCell->next = next;
        if (next != NULL)
            next->prev = newCell;
        if (newCell->prev != NULL)
            newCell->prev->next = newCell;
        else
            hd->free = newCell;
    }

    next = hd->allocated;
    cell->prev = NULL;
    cell->next = next;
    if (next != NULL)
        next->prev = cell;
    hd->allocated = cell;
    OS_RestoreInterrupts(enabled);
    return (char *)cell + OSi_HEAP_HEADERSIZE;
}
