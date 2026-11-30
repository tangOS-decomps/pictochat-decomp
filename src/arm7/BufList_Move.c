// decomp: module=arm7 addr=0x022c1238 name=BufList_Move
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nitro/os/interrupt.h"

extern int BufList_Remove(BufList *list, BufNode *node);
extern int BufList_Link(BufList *list, BufNode *node);

int BufList_Move(BufList *from, BufList *to, BufNode *node)
{
    int result;
    int token;

    if (node->tag != BUFNODE_TAG)
        return 1;

    token = OS_DisableIrqMask(0x01000000);
    result = BufList_Remove(from, node);
    if (result == 0)
        result = BufList_Link(to, node);
    OS_EnableIrqMask(token);
    return result;
}
