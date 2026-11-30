// flags: -O4,s -noThumb
#include "include/nitro/os/alloc.h"
#include "include/nitro/os/interrupt.h"

Cell *DLExtract(Cell *list, Cell *cell)
{
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }

    if (cell->prev == NULL) {
        list = cell->next;
    } else {
        cell->prev->next = cell->next;
    }

    return list;
}

// Free-list insert with coalescing. Walks the address-ordered list to find the
// first block at or above `blk`, links `blk` in, then merges forward into the
// successor and backward into the predecessor when they are adjacent. Returns
// the (possibly new) list head.

Cell *DLInsert(Cell *list, Cell *cell)
{
    Cell *prev = NULL;
    Cell *next = list;

    while (next != NULL) {
        if (cell <= next) {
            break;
        }
        prev = next;
        next = next->next;
    }

    cell->prev = prev;
    cell->next = next;

    if (next != NULL) {
        next->prev = cell;
        if ((Cell *)((char *)cell + cell->size) == next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != NULL) {
                next->prev = cell;
            }
        }
    }

    if (prev != NULL) {
        prev->next = cell;
        if ((Cell *)((char *)prev + prev->size) == cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != NULL) {
                next->prev = prev;
            }
        }
    } else {
        list = cell;
    }

    return list;
}

//
// Allocator: rounds the request up to a 0x20-aligned size plus a 0x20 header,
// walks the arena's free list for the first block that fits, and either unlinks
// the block whole (when the leftover is under 0x40) or splits it in place. The
// block is then pushed onto the in-use list and its payload address returned.
// Interrupts stay masked across the whole search via the OS_DisableInterrupts /
// OS_RestoreInterrupts pair, whose state rides in r0 on the arena-missing path.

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

void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr)
{
    OSHeapInfo *heapInfo;
    HeapDesc *hd;
    Cell *cell;
    u32 enabled;

    enabled = OS_DisableInterrupts();
    heapInfo = OSiHeapInfo[id];

    if (heap < 0) {
        heap = heapInfo->currentHeap;
    }
    cell = (Cell *)((char *)ptr - OSi_HEAP_HEADERSIZE);
    hd = &heapInfo->heapArray[heap];
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
    OS_RestoreInterrupts(enabled);
}

// Makes `heap` the arena's current heap (used when a caller passes a negative
// handle) and returns the previous one, with interrupts held off.
// NOTE: verify with --size 0x34, not funcs.json's 0x30 - the boundary excludes
// this function's own trailing pool word.

OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap)
{
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *heapInfo = OSiHeapInfo[id];
    OSHeapHandle prev = heapInfo->currentHeap;

    heapInfo->currentHeap = heap;
    OS_RestoreInterrupts(enabled);
    return prev;
}

//
// Puts the heap table for arena `id` at the start of the arena: the HeapDesc
// array sits right behind the OSHeapInfo header, every slot is stamped unused,
// and the space after the array (rounded up to 32 bytes) becomes the arena
// start that OS_CreateHeap carves heaps from. Returns that start.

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

// Carves a heap out of [start, end) (rounded in to 32 bytes) in the first unused
// slot of the arena's heap table. Returns the handle, or -1 when no slot is free.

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
