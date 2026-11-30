// decomp: module=arm7 addr=0x022c5dfc name=OS_SetCurrentHeap
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"

// Makes `heap` the arena's current heap (used when a caller passes a negative
// handle) and returns the previous one, with interrupts held off.
// NOTE: verify with --size 0x34, not funcs.json's 0x30 - the boundary excludes
// this function's own trailing pool word.

#include "include/nitro/os/alloc.h"

OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap)
{
    u32 enabled = OS_DisableInterrupts();
    OSHeapInfo *heapInfo = OSiHeapInfo[id];
    OSHeapHandle prev = heapInfo->currentHeap;

    heapInfo->currentHeap = heap;
    OS_RestoreInterrupts(enabled);
    return prev;
}
