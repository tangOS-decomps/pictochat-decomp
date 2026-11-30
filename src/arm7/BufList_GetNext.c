// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

BufNode *BufList_GetNext(BufNode *node)
{
    return node->next;
}
