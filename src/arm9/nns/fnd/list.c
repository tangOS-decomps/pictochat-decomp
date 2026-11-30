// flags: -O4,p
#include "include/nns_fnd.h"

void NNS_FndInitList(NNSFndList *list, u16 offset)
{
    list->headObject = NULL;
    list->tailObject = NULL;
    list->numObjects = 0;
    list->offset = offset;
}

void NNSi_FndSetFirstListObject(NNSFndList *list, void *object)
{
    NNSFndLink *link = NNS_FND_OBJ_TO_LINK(list, object);

    link->nextObject = NULL;
    link->prevObject = NULL;
    list->headObject = object;
    list->tailObject = object;
    list->numObjects++;
}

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

void NNS_FndRemoveListObject(NNSFndList *list, void *object)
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

void *NNS_FndGetNextListObject(NNSFndList *list, void *object)
{
    if (object == NULL)
        return list->headObject;
    return NNS_FND_OBJ_TO_LINK(list, object)->nextObject;
}

#pragma push
#pragma thumb on

void *NNS_FndGetPrevListObject(NNSFndList *list, void *object)
{
    if (object == NULL)
        return list->tailObject;
    return NNS_FND_OBJ_TO_LINK(list, object)->prevObject;
}
#pragma pop
