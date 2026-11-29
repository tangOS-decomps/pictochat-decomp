// decomp: module=arm7 addr=0x022c1238 name=BufList_Move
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
extern int BufList_Remove(BufList *list, BufNode *node);
extern int BufList_Link(BufList *list, BufNode *node);

int BufList_Move(BufList *from, BufList *to, BufNode *node)
{
    int result;
    int token;

    if (node->magic != 0xbf1d)
        return 1;

    token = OS_DisableIrqMask(0x01000000);
    result = BufList_Remove(from, node);
    if (result == 0)
        result = BufList_Link(to, node);
    OS_EnableIrqMask(token);
    return result;
}
