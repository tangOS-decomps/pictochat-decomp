// decomp: module=arm7 addr=0x022c105c name=BufList_Remove
// flags: -O4,s -noThumb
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

extern int OS_DisableIrqMask(unsigned int mask);
extern void OS_EnableIrqMask(int token);

int BufList_Remove(BufList *list, BufNode *node)
{
    int token;

    if (node->magic != 0xbf1d)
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
