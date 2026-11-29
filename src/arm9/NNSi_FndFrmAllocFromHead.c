// decomp: module=unk_autoload_0 addr=0x0232e640 name=NNSi_FndFrmAllocFromHead
#include "include/nns_fnd.h"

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
