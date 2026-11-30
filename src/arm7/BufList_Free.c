// decomp: module=arm7 addr=0x022c11b8 name=BufList_Free
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nitro/os/alloc.h"

// Frees a block made by BufList_Alloc: checks its 0xbf1d tag, unlinks it with
// BufList_Remove, then returns it to whichever allocator the ARM7 state block
// selects at +0x17c (0 = OS_FreeToHeap on the +0x180/+0x184 heap pair,
// 1 = the free function stored at +0x184).

extern int BufList_Remove(BufList *list, BufNode *node);

int BufList_Free(BufList *list, BufNode *node)
{
    /* The volatile read keeps the address and the loaded pointer in one register. */
    WlWork *work = *(WlWork *volatile *)0x0380fff4;
    int result;

    if (node->tag != BUFNODE_TAG)
        return 1;

    result = BufList_Remove(list, node);
    if (result == 0) {
        switch (work->buf.allocator) {
        case 0:
            OS_FreeToHeap(work->buf.alloc.arena, work->buf.free.heap, node);
            break;
        case 1:
            work->buf.free.func(node);
            break;
        }
    }
    return result;
}
