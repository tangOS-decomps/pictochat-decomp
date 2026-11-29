//cpp
// decomp: module=unk_autoload_0 addr=0x0232e084 name=NNS_FndInitList
#include "include/nns_fnd.h"

extern "C" void NNS_FndInitList(NNSFndList *list, u16 offset)
{
    list->headObject = NULL;
    list->tailObject = NULL;
    list->numObjects = 0;
    list->offset = offset;
}
