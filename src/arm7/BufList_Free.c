// decomp: module=arm7 addr=0x022c11b8 name=BufList_Free
// flags: -O4,s -noThumb

// Frees a block made by BufList_Alloc: checks its 0xbf1d tag, unlinks it with
// BufList_Remove, then returns it to whichever allocator the ARM7 state block
// selects at +0x17c (0 = OS_FreeToHeap on the +0x180/+0x184 heap pair,
// 1 = the free function stored at +0x184).

typedef struct BufNode {
    struct BufNode *prev;
    struct BufNode *next;
    unsigned short owner;
    unsigned short tag;     /* +0xa, 0xbf1d while allocated */
} BufNode;

typedef struct BufList BufList;

typedef struct WlWork {
    unsigned char pad[0x17c];
    int allocator;          /* +0x17c */
    void *heap;             /* +0x180 */
    void *heapEnd;          /* +0x184, also the free function for allocator 1 */
} WlWork;

extern int BufList_Remove(BufList *list, BufNode *node);
extern void OS_FreeToHeap(void *heap, void *heapEnd, void *blk);

int BufList_Free(BufList *list, BufNode *node)
{
    /* The volatile read keeps the address and the loaded pointer in one register. */
    WlWork *work = *(WlWork *volatile *)0x0380fff4;
    int result;

    if (node->tag != 0xbf1d)
        return 1;

    result = BufList_Remove(list, node);
    if (result == 0) {
        switch (work->allocator) {
        case 0:
            OS_FreeToHeap(work->heap, work->heapEnd, node);
            break;
        case 1:
            ((void (*)(void *))work->heapEnd)(node);
            break;
        }
    }
    return result;
}
