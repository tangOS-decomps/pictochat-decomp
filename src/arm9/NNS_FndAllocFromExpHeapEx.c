// decomp: module=unk_autoload_0 addr=0x0232e5c8 name=NNS_FndAllocFromExpHeapEx
#include "include/nns_fnd.h"

#define MIN_ALIGNMENT 4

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
