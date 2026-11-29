// decomp: module=unk_autoload_0 addr=0x0232e104 name=NNS_FndInsertListObject
#include "include/nns_fnd.h"


void NNS_FndInsertListObject(NNSFndList *list, void *target, void *object)
{
    if (target == NULL) {
        NNS_FndAppendListObject(list, object);
    } else if (target == list->headObject) {
        NNS_FndPrependListObject(list, object);
    } else {
        NNSFndLink *link = NNS_FND_OBJ_TO_LINK(list, object);
        void *prevObj = NNS_FND_OBJ_TO_LINK(list, target)->prevObject;
        NNSFndLink *prevLink = NNS_FND_OBJ_TO_LINK(list, prevObj);

        link->prevObject = prevObj;
        link->nextObject = target;
        prevLink->nextObject = object;
        NNS_FND_OBJ_TO_LINK(list, target)->prevObject = object;
        list->numObjects++;
    }
}
