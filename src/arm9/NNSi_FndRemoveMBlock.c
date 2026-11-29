// decomp: module=unk_autoload_0 addr=0x0232e27c name=NNSi_FndRemoveMBlock
#include "include/nns_fnd.h"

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
