#include "include/nns_fnd.h"

void *NNS_FndGetNextListObject(NNSFndList *list, void *object)
{
    if (object == NULL)
        return list->headObject;
    return NNS_FND_OBJ_TO_LINK(list, object)->nextObject;
}
