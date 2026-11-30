// flags: -O4,p
#include "include/nns_fnd.h"

#pragma push
#pragma thumb on

// The whole span a block occupies: its alignment padding, header and body.
void NNSi_FndGetRegionOfMBlock(NNSiMemRegion *region, NNSiFndExpHeapMBlockHead *block)
{
    u16 alignment = NNSi_FndGetBitValue(block->attribute, 8, 7);

    region->start = (u8 *)block - alignment;
    region->end = (void *)(block->blockSize + (u32)(block + 1));
}
#pragma pop

NNSiFndExpHeapMBlockHead *NNSi_FndRemoveMBlock(NNSiFndExpMBlockList *list, NNSiFndExpHeapMBlockHead *block)
{
    NNSiFndExpHeapMBlockHead *prev = block->pMBHeadPrev;
    NNSiFndExpHeapMBlockHead *next = block->pMBHeadNext;

    if (prev != NULL)
        prev->pMBHeadNext = next;
    else
        list->head = next;

    if (next != NULL)
        next->pMBHeadPrev = prev;
    else
        list->tail = prev;

    return prev;
}

// Links target in after prev, or at the head when prev is NULL.
NNSiFndExpHeapMBlockHead *NNSi_FndInsertMBlock(NNSiFndExpMBlockList *list,
                                                          NNSiFndExpHeapMBlockHead *target,
                                                          NNSiFndExpHeapMBlockHead *prev)
{
    NNSiFndExpHeapMBlockHead *next;

    target->pMBHeadPrev = prev;
    if (prev != NULL) {
        next = prev->pMBHeadNext;
        prev->pMBHeadNext = target;
    } else {
        next = list->head;
        list->head = target;
    }

    target->pMBHeadNext = next;
    if (next != NULL)
        next->pMBHeadPrev = target;
    else
        list->tail = target;

    return target;
}

NNSiFndExpHeapMBlockHead *NNSi_FndInitMBlock(const NNSiMemRegion *region, u16 signature)
{
    NNSiFndExpHeapMBlockHead *block = (NNSiFndExpHeapMBlockHead *)region->start;

    block->signature = signature;
    block->attribute = 0;
    block->blockSize = (u32)region->end - (u32)(block + 1);
    block->pMBHeadPrev = NULL;
    block->pMBHeadNext = NULL;
    return block;
}

NNSiFndHeapHead *NNSi_FndInitExpHeap(void *startAddress, void *endAddress, u16 optFlag)
{
    NNSiFndHeapHead *heap = (NNSiFndHeapHead *)startAddress;
    NNSiFndExpHeapHead *expHeap = (NNSiFndExpHeapHead *)(heap + 1);

    NNSi_FndInitHeapHead(heap, NNSI_EXPHEAP_SIGNATURE, expHeap + 1, endAddress, optFlag);
    expHeap->groupID = 0;
    expHeap->feature = 0;
    NNSi_FndSetBitValue(expHeap->feature, 0, 1, NNS_FND_EXPHEAP_ALLOC_MODE_FIRST);
    {
        NNSiFndExpHeapMBlockHead *block;
        NNSiMemRegion region;

        region.start = heap->heapStart;
        region.end = heap->heapEnd;
        block = NNSi_FndInitMBlock(&region, NNSI_EXPHEAP_FREE_SIGNATURE);
        expHeap->mbFreeList.head = block;
        expHeap->mbFreeList.tail = block;
        expHeap->mbUsedList.head = NULL;
        expHeap->mbUsedList.tail = NULL;
        return heap;
    }
}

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

// Searches the free list from the front: first fit, or best fit in NEAR mode.
void *NNSi_FndAllocFromHead(NNSiFndHeapHead *heap, u32 size, int alignment)
{
    NNSiFndExpHeapHead *expHeap = GetExpHeapHeadPtrFromHeapHead(heap);
    const BOOL allocFirst = GetAllocMode(expHeap) == NNS_FND_EXPHEAP_ALLOC_MODE_FIRST;
    NNSiFndExpHeapMBlockHead *block = NULL;
    NNSiFndExpHeapMBlockHead *found = NULL;
    u32 foundSize = 0xffffffff;
    void *foundMBlock = NULL;

    for (block = expHeap->mbFreeList.head; block != NULL; block = block->pMBHeadNext) {
        void *const mblock = GetMemPtrForMBlock(block);
        void *const reqMBlock = NNSi_FndRoundUpPtr(mblock, alignment);
        const u32 offset = GetOffsetFromPtr(mblock, reqMBlock);

        if (block->blockSize >= size + offset && foundSize > block->blockSize) {
            found = block;
            foundSize = block->blockSize;
            foundMBlock = reqMBlock;
            if (allocFirst || foundSize == size)
                break;
        }
    }

    if (found != NULL)
        return NNSi_FndAllocUsedBlockFromFreeBlock(expHeap, found, foundMBlock, size, NNS_FND_EXPHEAP_ALLOC_DIR_FRONT);
    return NULL;
}

// Searches the free list from the back and places the block at the end of
// the free block it picks.
void *NNSi_FndAllocFromTail(NNSiFndHeapHead *heap, u32 size, int alignment)
{
    NNSiFndExpHeapHead *expHeap = GetExpHeapHeadPtrFromHeapHead(heap);
    const BOOL allocFirst = GetAllocMode(expHeap) == NNS_FND_EXPHEAP_ALLOC_MODE_FIRST;
    NNSiFndExpHeapMBlockHead *block = NULL;
    NNSiFndExpHeapMBlockHead *found = NULL;
    u32 foundSize = 0xffffffff;
    void *foundMBlock = NULL;

    for (block = expHeap->mbFreeList.tail; block != NULL; block = block->pMBHeadPrev) {
        void *const mblock = GetMemPtrForMBlock(block);
        void *const mblockEnd = AddU32ToPtr(mblock, block->blockSize);
        void *const reqMBlock = NNSi_FndRoundDownPtr(SubU32ToPtr(mblockEnd, size), alignment);

        if (ComparePtr(reqMBlock, mblock) >= 0 && foundSize > block->blockSize) {
            found = block;
            foundSize = block->blockSize;
            foundMBlock = reqMBlock;
            if (allocFirst || foundSize == size)
                break;
        }
    }

    if (found != NULL)
        return NNSi_FndAllocUsedBlockFromFreeBlock(expHeap, found, foundMBlock, size, NNS_FND_EXPHEAP_ALLOC_DIR_REAR);
    return NULL;
}

// Returns a freed region to the free list, merging it with the free blocks
// directly before and after it.
BOOL NNSi_FndRecycleRegion(NNSiFndExpHeapHead *expHeap, const NNSiMemRegion *region)
{
    NNSiFndExpHeapMBlockHead *prevFree = NULL;
    NNSiMemRegion freeRgn = *region;

    {
        NNSiFndExpHeapMBlockHead *block;

        for (block = expHeap->mbFreeList.head; block != NULL; block = block->pMBHeadNext) {
            if ((void *)block < region->start) {
                prevFree = block;
                continue;
            }
            if ((void *)block == region->end) {
                freeRgn.end = GetMBlockEndAddr(block);
                NNSi_FndRemoveMBlock(&expHeap->mbFreeList, block);
            }
            break;
        }
    }

    if (prevFree != NULL && GetMBlockEndAddr(prevFree) == region->start) {
        freeRgn.start = prevFree;
        prevFree = NNSi_FndRemoveMBlock(&expHeap->mbFreeList, prevFree);
    }

    if (GetOffsetFromPtr(freeRgn.start, freeRgn.end) < sizeof(NNSiFndExpHeapMBlockHead))
        return FALSE;

    NNSi_FndInsertMBlock(&expHeap->mbFreeList, NNSi_FndInitMBlock(&freeRgn, NNSI_EXPHEAP_FREE_SIGNATURE), prevFree);
    return TRUE;
}
