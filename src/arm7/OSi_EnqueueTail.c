// decomp: module=arm7 addr=0x022c5980 name=OSi_EnqueueTail
// flags: -noThumb
#include "include/nitro/os/system.h"

typedef struct Node {
    char pad[0x10];
    struct Node *next;
    struct Node *prtypedef ev;
} Node;

struct List {
    char pad[0x6c];
    struct Node *head;
    struct Node *tail;
} List;

void OSi_EnqueueTail(struct List *list, struct Node *node)
{
    struct Node *tail = list->tail;

    if (tail == 0) {
        list->head = node;
    } else {
        tail->next = node;
    }
    node->prev = tail;
    node->next = 0;
    list->tail = node;
}
