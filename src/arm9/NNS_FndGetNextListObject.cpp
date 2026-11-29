//cpp
// decomp: module=unk_autoload_0 addr=0x0232e178 name=NNS_FndGetNextListObject
#include "include/nns_fnd.h"

extern "C" void *NNS_FndGetNextListObject(NNSFndList *list, void *object)
{
    if (object == NULL)
        return list->headObject;
    return NNS_FND_OBJ_TO_LINK(list, object)->nextObject;
}
