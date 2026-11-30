// decomp: module=arm7 addr=0x022da6a0 name=WlWork_DrainPendingList
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Drains the pending-entry list at +0x1f4 of the ARM7 state block: each entry
// is handed to the queue at +0x304 and, once accepted, unlinked. Stops early
// if the queue refuses an entry.

void WlWork_DrainPendingList(void)
{
    char *base = *(char **)0x0380fff4;
    int item = *(int *)(base + 0x1f4);

    while (item != -1) {
        if (FUN_037c9e90(*(void **)(base + 0x304), item, 0) == 0) break;
        base = *(char **)0x0380fff4;
        FUN_037c583c(base + 0x1f4, item);
        base = *(char **)0x0380fff4;
        item = *(int *)(base + 0x1f4);
    }
}
