#include "include/os_arena.h"
#include "include/nitro/os/arena.h"

void OS_SetArenaLo(OSArenaId id, void *newLo)
{
    OSi_ArenaInfo.lo[id] = newLo;
}
