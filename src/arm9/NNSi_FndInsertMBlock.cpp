//cpp
// decomp: module=unk_autoload_0 addr=0x0232e298 name=NNSi_FndInsertMBlock
#include "include/nns_fnd.h"

// Links target in after prev, or at the head when prev is NULL.
extern "C" NNSiFndExpHeapMBlockHead *NNSi_FndInsertMBlock(NNSiFndExpMBlockList *list,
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
