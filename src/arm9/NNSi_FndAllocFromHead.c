// decomp: module=unk_autoload_0 addr=0x0232e424 name=NNSi_FndAllocFromHead
#include "include/nns_fnd.h"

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
