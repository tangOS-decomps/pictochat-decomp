// decomp: module=arm7 addr=0x022c5d90 name=OS_FreeToHeap
// flags: -O4,s -noThumb
#include "include/nitro/os/alloc.h"
#include "include/nitro/os/interrupt.h"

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
