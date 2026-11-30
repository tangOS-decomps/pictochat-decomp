// flags: -O4,s -noThumb

#include "include/os_arena.h"

void *OS_GetArenaLo(OSArenaId id)
{
    return OSi_ArenaInfo.lo[id];
}
