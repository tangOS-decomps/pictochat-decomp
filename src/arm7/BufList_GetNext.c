// decomp: module=arm7 addr=0x022c1330 name=BufList_GetNext
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

BufNode *BufList_GetNext(BufNode *node)
{
    return node->next;
}
