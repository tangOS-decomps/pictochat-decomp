// decomp: module=unk_autoload_0 addr=0x0232e324 name=NNSi_FndAllocUsedBlockFromFreeBlock
#include "include/nns_fnd.h"

// Carves a used block for mem..mem+size out of a free block; the free space
// left on either side goes back on the free list if it is big enough to hold
// a block of its own, otherwise it becomes padding of the used block.
void *NNSi_FndAllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *expHeap, NNSiFndExpHeapMBlockHead *freeBlock, void *mem, u32 size,
                   u16 direction)
{
    NNSiMemRegion freeRgnT;
    NNSiMemRegion freeRgnB;
    NNSiFndExpHeapMBlockHead *freePrev;

    NNSi_FndGetRegionOfMBlock(&freeRgnT, freeBlock);
    freeRgnB.end = freeRgnT.end;
    freeRgnB.start = (void *)(size + (u32)mem);
    freeRgnT.end = (u8 *)mem - sizeof(NNSiFndExpHeapMBlockHead);

    freePrev = NNSi_FndRemoveMBlock(&expHeap->mbFreeList, freeBlock);

    if (GetOffsetFromPtr(freeRgnT.start, freeRgnT.end) < sizeof(NNSiFndExpHeapMBlockHead) + NNSI_EXPHEAP_MIN_FREE_BLOCK_SIZE) {
        freeRgnT.end = freeRgnT.start;
    } else {
        freePrev = NNSi_FndInsertMBlock(&expHeap->mbFreeList,
                                        NNSi_FndInitMBlock(&freeRgnT, NNSI_EXPHEAP_FREE_SIGNATURE), freePrev);
    }

    if (GetOffsetFromPtr(freeRgnB.start, freeRgnB.end) < sizeof(NNSiFndExpHeapMBlockHead) + NNSI_EXPHEAP_MIN_FREE_BLOCK_SIZE) {
        freeRgnB.start = freeRgnB.end;
    } else {
        NNSi_FndInsertMBlock(&expHeap->mbFreeList, NNSi_FndInitMBlock(&freeRgnB, NNSI_EXPHEAP_FREE_SIGNATURE),
                             freePrev);
    }

    FillAllocMemory((NNSiFndHeapHead *)expHeap - 1, freeRgnT.end, GetOffsetFromPtr(freeRgnT.end, freeRgnB.start));

    {
        NNSiFndExpHeapMBlockHead *usedBlock;
        NNSiMemRegion region;

        region.start = (u8 *)mem - sizeof(NNSiFndExpHeapMBlockHead);
        region.end = freeRgnB.start;

        usedBlock = NNSi_FndInitMBlock(&region, NNSI_EXPHEAP_USED_SIGNATURE);
        SetAllocDirForMBlock(usedBlock, direction);
        SetAlignmentForMBlock(usedBlock, (u16)GetOffsetFromPtr(freeRgnT.end, usedBlock));
        SetGroupIDForMBlock(usedBlock, expHeap->groupID);
        NNSi_FndInsertMBlock(&expHeap->mbUsedList, usedBlock, expHeap->mbUsedList.tail);
    }
    return mem;
}
