// decomp: module=arm7 addr=0x022c12a4 name=BufList_Link
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"

typedef struct BufNode {
    struct BufNode *prev;
    struct BufNode *next;
    unsigned short owner;
    unsigned short magic;
} BufNode;

typedef struct BufList {
    BufNode *head;
    BufNode *tail;
    unsigned short count;
    unsigned short id;
} BufList;

int BufList_Link(BufList *list, BufNode *node)
{
    int token;

    if (node->magic != 0xbf1d)
        return 1;
    if (node->owner != 0)
        return 2;

    token = OS_DisableIrqMask(0x01000000);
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
    list->tail = node;
    list->count++;
    OS_EnableIrqMask(token);
    return 0;
}
