// decomp: module=arm7 addr=0x022d6c00 name=WlWork_ResetSlotLists
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Empties the four index lists of the shared wireless work area (0xffff = no
// entry) and gives each of the 24 slots its buffer from the static table.

extern WlWork *G_0380fff4;
extern void *const G_02316374[24];
extern void FUN_037c5628(int a, int b);

void WlWork_ResetSlotLists(void)
{
    WlWork *work = G_0380fff4;
    u32 i;

    work->taskLowestClass = 0;
    work->taskCurClass = 0;
    for (i = 0; i < 4; i++) {
        work->taskHead[i] = work->taskTail[i] = 0xffff;
    }
    for (i = 0; i < 24; i++) {
        work->task[i].next = 0xffff;
        work->task[i].queued = 0;
        work->task[i].buffer = G_02316374[i];
    }
    FUN_037c5628(3, 0xc);
}
