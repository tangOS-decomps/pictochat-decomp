#include "include/os_arena.h"
#include "include/nitro/os/arena.h"

void OS_SetArenaHi(OSArenaId id, void *newHi)
{
    OSi_ArenaInfo.hi[id] = newHi;
}
