// flags: -O4,p
#include "include/nns_fnd.h"

#define MIN_ALIGNMENT 4

NNSiFndHeapHead *NNS_FndCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag)
{
    void *endAddress = NNSi_FndRoundDownPtr(AddU32ToPtr(startAddress, size), MIN_ALIGNMENT);

    startAddress = NNSi_FndRoundUpPtr(startAddress, MIN_ALIGNMENT);
    if ((u32)startAddress > (u32)endAddress
        || GetOffsetFromPtr(startAddress, endAddress) < sizeof(NNSiFndHeapHead) + sizeof(NNSiFndExpHeapHead)
                                                            + sizeof(NNSiFndExpHeapMBlockHead) + MIN_ALIGNMENT)
        return NNS_FND_HEAP_INVALID_HANDLE;

    return NNSi_FndInitExpHeap(startAddress, endAddress, optFlag);
}

void NNS_FndDestroyExpHeap(NNSiFndHeapHead *heap)
{
    NNSi_FndFinalizeHeap(heap);
}

// A negative alignment allocates from the tail of the heap.
void *NNS_FndAllocFromExpHeapEx(NNSiFndHeapHead *heap, u32 size, int alignment)
{
    void *memory;

    if (size == 0)
        size = 1;
    size = NNSi_FndRoundUp(size, MIN_ALIGNMENT);
    if (alignment >= 0)
        memory = NNSi_FndAllocFromHead(heap, size, alignment);
    else
        memory = NNSi_FndAllocFromTail(heap, size, -alignment);
    return memory;
}
