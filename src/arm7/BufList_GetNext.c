// decomp: module=arm7 addr=0x022c1330 name=BufList_GetNext
// flags: -O4,s -noThumb

typedef struct BufNode {
    struct BufNode *prev;
    struct BufNode *next;
    unsigned short owner;
    unsigned short magic;
} BufNode;

BufNode *BufList_GetNext(BufNode *node)
{
    return node->next;
}
