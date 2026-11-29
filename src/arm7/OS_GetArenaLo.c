// decomp: module=arm7 addr=0x022c5aa0 name=OS_GetArenaLo
// flags: -O4,s -noThumb

#include "include/os_arena.h"

void *OS_GetArenaLo(OSArenaId id)
{
    return OSi_ArenaInfo.lo[id];
}
