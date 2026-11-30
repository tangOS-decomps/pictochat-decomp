// decomp: module=arm7 addr=0x022c111c name=BufList_Alloc
// flags: -O4,s -noThumb
// size: 0x9c - the nominal 0x94 excludes the two trailing pool words
// (0x0380fff4 and the 0xbf1d tag).
#include "include/wl_work_arm7.h"
#include "include/nitro/os/alloc.h"

// Allocates a block of `size` payload bytes plus the 0xc-byte BufNode header,
// using whichever allocator the ARM7 state block selects at +0x17c: 0 = the
// built-in pool allocator OS_AllocFromHeap driven by the heap pair at +0x180/+0x184,
// 1 = an indirect allocator whose function pointer sits at +0x180. Any other
// selector leaves `blk` untouched - that is the ROM's own behaviour, the
// default arm branches straight to the null test with r4 never written.
//
// On success the block is stamped with the 0xbf1d signature at +0xa, its +0x8
// word is cleared, and BufList_Link links it onto `list`.

extern void BufList_Link(BufList *list, BufNode *blk, int flags);

BufNode *BufList_Alloc(BufList *list, u32 size)
{
    WlWork *c = WL_WORK;
    BufNode *blk;

    if (size == 0) {
        return 0;
    }

    switch (c->buf.allocator) {
    case 0:
        blk = OS_AllocFromHeap(c->buf.alloc.arena, c->buf.free.heap, size + sizeof(BufNode));
        break;
    case 1:
        blk = c->buf.alloc.func(size + sizeof(BufNode));
        break;
    }

    if (blk == 0) {
        return 0;
    }

    blk->tag = BUFNODE_TAG;
    blk->owner = 0;
    BufList_Link(list, blk, 0);
    return blk;
}
