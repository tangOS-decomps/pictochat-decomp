// decomp: module=arm7 addr=0x022c0fec name=BufList_Append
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
    node->magic = 0xbf1d;
    list->tail = node;
    list->count++;
    OS_EnableIrqMask(token);
    return 0;
}
