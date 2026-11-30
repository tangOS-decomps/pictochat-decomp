// decomp: module=arm7 addr=0x022c5b9c name=OS_SetArenaLo
// flags: -O4,s -noThumb

#include "include/os_arena.h"
#include "include/nitro/os/arena.h"

void OS_SetArenaLo(OSArenaId id, void *p)
{
    OSi_ArenaInfo.lo[id] = p;
}
