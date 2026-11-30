#pragma thumb on
#include "include/nns_fnd.h"

void *NNS_FndGetPrevListObject(NNSFndList *list, void *object)
{
    if (object == NULL)
        return list->tailObject;
    return NNS_FND_OBJ_TO_LINK(list, object)->prevObject;
}
