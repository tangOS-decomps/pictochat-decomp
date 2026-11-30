// decomp: module=arm7 addr=0x022c5b88 name=OS_SetArenaHi
// flags: -O4,s -noThumb

#include "include/os_arena.h"
#include "include/nitro/os/arena.h"

void OS_SetArenaHi(OSArenaId id, void *p)
{
    OSi_ArenaInfo.hi[id] = p;
}
