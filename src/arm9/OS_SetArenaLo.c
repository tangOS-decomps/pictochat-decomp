// decomp: module=unk_autoload_0 addr=0x02331798 name=OS_SetArenaLo
#include "include/os_arena.h"
#include "include/nitro/os/arena.h"

void OS_SetArenaLo(OSArenaId id, void *newLo)
{
    OSi_ArenaInfo.lo[id] = newLo;
}
