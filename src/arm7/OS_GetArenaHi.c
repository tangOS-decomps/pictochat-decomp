// flags: -O4,s -noThumb

#include "include/os_arena.h"

void *OS_GetArenaHi(OSArenaId id)
{
    return OSi_ArenaInfo.hi[id];
}
