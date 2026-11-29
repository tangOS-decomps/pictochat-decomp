// decomp: module=arm7 addr=0x022c5a8c name=OS_GetArenaHi
// flags: -O4,s -noThumb

#include "include/os_arena.h"

void *OS_GetArenaHi(OSArenaId id)
{
    return OSi_ArenaInfo.hi[id];
}
