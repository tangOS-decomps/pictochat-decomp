#include "include/nns_fnd.h"

void NNS_FndInitList(NNSFndList *list, u16 offset)
{
    list->headObject = NULL;
    list->tailObject = NULL;
    list->numObjects = 0;
    list->offset = offset;
}
