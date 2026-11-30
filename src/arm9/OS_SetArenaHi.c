// decomp: module=unk_autoload_0 addr=0x0233178c name=OS_SetArenaHi
#include "include/os_arena.h"
#include "include/nitro/os/arena.h"

void OS_SetArenaHi(OSArenaId id, void *newHi)
{
    OSi_ArenaInfo.hi[id] = newHi;
}
