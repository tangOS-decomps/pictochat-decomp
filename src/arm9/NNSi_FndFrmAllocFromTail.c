// decomp: module=unk_autoload_0 addr=0x0232e680 name=NNSi_FndFrmAllocFromTail
#include "include/nns_fnd.h"

void *NNSi_FndFrmAllocFromTail(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment)
{
    void *newBlock = NNSi_FndRoundDownPtr(SubU32ToPtr(frmHeap->tailAllocator, size), alignment);

    if ((u32)newBlock < (u32)frmHeap->headAllocator)
        return NULL;

    FillAllocMemory(GetHeapHeadPtrFromFrmHeapHead(frmHeap), newBlock, GetOffsetFromPtr(newBlock, frmHeap->tailAllocator));
    frmHeap->tailAllocator = newBlock;
    return newBlock;
}
