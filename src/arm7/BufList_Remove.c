// decomp: module=arm7 addr=0x022c105c name=BufList_Remove
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nitro/os/interrupt.h"

int BufList_Remove(BufList *list, BufNode *node)
{
    int token;

    if (node->tag != BUFNODE_TAG)
        return 1;
    if (node->owner != list->id)
        return 2;

    token = OS_DisableIrqMask(0x01000000);
    list->count--;
    if (list->count == 0) {
        list->head = (BufNode *)-1;
        list->tail = (BufNode *)-1;
    } else if (node == list->head) {
        BufNode *next = node->next;
        list->head = next;
        next->prev = (BufNode *)-1;
    } else {
        BufNode *prev = node->prev;
        if (node == list->tail) {
            list->tail = prev;
            prev->next = (BufNode *)-1;
        } else {
            node->next->prev = prev;
            node->prev->next = node->next;
        }
    }
    node->owner = 0;
    OS_EnableIrqMask(token);
    return 0;
}
