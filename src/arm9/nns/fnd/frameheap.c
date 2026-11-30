// flags: -O4,p
#include "include/nns_fnd.h"
#include "include/nns_sndheap.h"

NNSiFndHeapHead *NNSi_FndInitFrameHeap(void *startAddress, void *endAddress, u16 optFlag)
{
    NNSiFndHeapHead *heap = (NNSiFndHeapHead *)startAddress;
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);

    NNSi_FndInitHeapHead(heap, NNSI_FRMHEAP_SIGNATURE, AddU32ToPtr(frmHeap, sizeof(NNSiFndFrmHeapHead)), endAddress,
                         optFlag);
    frmHeap->headAllocator = heap->heapStart;
    frmHeap->tailAllocator = heap->heapEnd;
    frmHeap->pState = NULL;
    return heap;
}

void *NNSi_FndFrmAllocFromHead(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment)
{
    void *newBlock = NNSi_FndRoundUpPtr(frmHeap->headAllocator, alignment);
    void *endAddress = AddU32ToPtr(newBlock, size);

    if ((u32)endAddress > (u32)frmHeap->tailAllocator)
        return NULL;

    FillAllocMemory(GetHeapHeadPtrFromFrmHeapHead(frmHeap), frmHeap->headAllocator,
                    GetOffsetFromPtr(frmHeap->headAllocator, endAddress));
    frmHeap->headAllocator = endAddress;
    return newBlock;
}

void *NNSi_FndFrmAllocFromTail(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment)
{
    void *newBlock = NNSi_FndRoundDownPtr(SubU32ToPtr(frmHeap->tailAllocator, size), alignment);

    if ((u32)newBlock < (u32)frmHeap->headAllocator)
        return NULL;

    FillAllocMemory(GetHeapHeadPtrFromFrmHeapHead(frmHeap), newBlock, GetOffsetFromPtr(newBlock, frmHeap->tailAllocator));
    frmHeap->tailAllocator = newBlock;
    return newBlock;
}

void NNSi_FndFrmFreeHead(NNSiFndHeapHead *heap)
{
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);

    frmHeap->headAllocator = heap->heapStart;
    frmHeap->pState = NULL;
}

void NNSi_FndFrmFreeTail(NNSiFndHeapHead *heap)
{
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);
    NNSiFndFrmHeapState *state;

    // Saved states must not bring back tail allocations freed here.
    for (state = frmHeap->pState; state != NULL; state = state->pPrevState)
        state->tailAllocator = heap->heapEnd;
    frmHeap->tailAllocator = heap->heapEnd;
}

#define MIN_ALIGNMENT 4

NNSiFndHeapHead *NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag)
{
    void *endAddress = NNSi_FndRoundDownPtr(AddU32ToPtr(startAddress, size), MIN_ALIGNMENT);

    startAddress = NNSi_FndRoundUpPtr(startAddress, MIN_ALIGNMENT);
    if ((u32)startAddress > (u32)endAddress
        || GetOffsetFromPtr(startAddress, endAddress) < sizeof(NNSiFndHeapHead) + sizeof(NNSiFndFrmHeapHead))
        return NNS_FND_HEAP_INVALID_HANDLE;

    return NNSi_FndInitFrameHeap(startAddress, endAddress, optFlag);
}

void NNS_FndDestroyFrmHeap(NNSiFndHeapHead *heap)
{
    NNSi_FndFinalizeHeap(heap);
}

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

void NNS_FndFreeToFrmHeap(NNSiFndHeapHead *heap, int mode)
{
    if (mode & NNS_FND_FRMHEAP_FREE_HEAD)
        NNSi_FndFrmFreeHead(heap);
    if (mode & NNS_FND_FRMHEAP_FREE_TAIL)
        NNSi_FndFrmFreeTail(heap);
}
