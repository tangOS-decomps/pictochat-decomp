// decomp: module=arm7 addr=0x022c0fec name=BufList_Append
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nitro/os/interrupt.h"

int BufList_Append(BufList *list, BufNode *node)
{
    int token = OS_DisableIrqMask(0x01000000);

    if (list->count == 0) {
        node->prev = (BufNode *)-1;
        list->head = node;
    } else {
        BufNode *tail = list->tail;
        node->prev = tail;
        tail->next = node;
    }
    node->next = (BufNode *)-1;
    node->owner = list->id;
    node->tag = BUFNODE_TAG;
    list->tail = node;
    list->count++;
    OS_EnableIrqMask(token);
    return 0;
}
