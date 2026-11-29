//cpp
// decomp: module=unk_autoload_0 addr=0x0232e188 name=NNS_FndGetPrevListObject
#pragma thumb on
#include "include/nns_fnd.h"

extern "C" void *NNS_FndGetPrevListObject(NNSFndList *list, void *object)
{
    if (object == NULL)
        return list->tailObject;
    return NNS_FND_OBJ_TO_LINK(list, object)->prevObject;
}
