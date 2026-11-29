// decomp: module=unk_autoload_0 addr=0x0232e710 name=NNS_FndAllocFromFrmHeapEx
#include "include/nns_fnd.h"

#define MIN_ALIGNMENT 4

// A negative alignment allocates from the back of the heap.
void *NNS_FndAllocFromFrmHeapEx(NNSiFndHeapHead *heap, u32 size, int alignment)
{
    void *memory = NULL;
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);

    if (size == 0)
        size = 1;
    size = NNSi_FndRoundUp(size, MIN_ALIGNMENT);

    if (alignment >= 0)
        memory = NNSi_FndFrmAllocFromHead(frmHeap, size, alignment);
    else
        memory = NNSi_FndFrmAllocFromTail(frmHeap, size, -alignment);
    return memory;
}
