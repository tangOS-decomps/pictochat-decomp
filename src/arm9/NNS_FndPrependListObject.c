// decomp: module=unk_autoload_0 addr=0x0232e0d8 name=NNS_FndPrependListObject
#include "include/nns_fnd.h"


void NNS_FndPrependListObject(NNSFndList *list, void *object)
{
    if (list->headObject == NULL) {
        NNSi_FndSetFirstListObject(list, object);
    } else {
        NNSFndLink *link = NNS_FND_OBJ_TO_LINK(list, object);

        link->prevObject = NULL;
        link->nextObject = list->headObject;
        NNS_FND_OBJ_TO_LINK(list, list->headObject)->prevObject = object;
        list->headObject = object;
        list->numObjects++;
    }
}
