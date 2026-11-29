//cpp
// decomp: module=unk_autoload_0 addr=0x0232e090 name=NNSi_FndSetFirstListObject
#include "include/nns_fnd.h"

extern "C" void NNSi_FndSetFirstListObject(NNSFndList *list, void *object)
{
    NNSFndLink *link = NNS_FND_OBJ_TO_LINK(list, object);

    link->nextObject = NULL;
    link->prevObject = NULL;
    list->headObject = object;
    list->tailObject = object;
    list->numObjects++;
}
