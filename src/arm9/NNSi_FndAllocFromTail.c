// decomp: module=unk_autoload_0 addr=0x0232e4a0 name=NNSi_FndAllocFromTail
#include "include/nns_fnd.h"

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
