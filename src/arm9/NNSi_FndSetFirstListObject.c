#include "include/nns_fnd.h"

void NNSi_FndSetFirstListObject(NNSFndList *list, void *object)
{
    NNSFndLink *link = NNS_FND_OBJ_TO_LINK(list, object);

    link->nextObject = NULL;
    link->prevObject = NULL;
    list->headObject = object;
    list->tailObject = object;
    list->numObjects++;
}
