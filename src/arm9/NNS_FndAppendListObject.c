// decomp: module=unk_autoload_0 addr=0x0232e0ac name=NNS_FndAppendListObject
#include "include/nns_fnd.h"


void NNS_FndAppendListObject(NNSFndList *list, void *object)
{
    if (list->headObject == NULL) {
        NNSi_FndSetFirstListObject(list, object);
    } else {
        NNSFndLink *link = NNS_FND_OBJ_TO_LINK(list, object);

        link->prevObject = list->tailObject;
        link->nextObject = NULL;
        NNS_FND_OBJ_TO_LINK(list, list->tailObject)->nextObject = object;
        list->tailObject = object;
        list->numObjects++;
    }
}
