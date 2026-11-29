//cpp
// decomp: module=unk_autoload_0 addr=0x0232e13c name=NNS_FndRemoveListObject
#include "include/nns_fnd.h"

extern "C" void NNS_FndRemoveListObject(NNSFndList *list, void *object)
{
    NNSFndLink *link = NNS_FND_OBJ_TO_LINK(list, object);

    if (link->prevObject == NULL)
        list->headObject = link->nextObject;
    else
        NNS_FND_OBJ_TO_LINK(list, link->prevObject)->nextObject = link->nextObject;

    if (link->nextObject == NULL)
        list->tailObject = link->prevObject;
    else
        NNS_FND_OBJ_TO_LINK(list, link->nextObject)->prevObject = link->prevObject;

    link->prevObject = NULL;
    link->nextObject = NULL;
    list->numObjects--;
}
