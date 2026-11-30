// decomp: module=unk_autoload_0 addr=0x02331718 name=OS_GetInitArenaLo
#include "include/os_arena.h"
#include "include/nitro/os/arena.h"
#include "include/nitro/os/system.h"

void *OS_GetInitArenaLo(OSArenaId id)
{
    switch (id) {
    case OS_ARENA_MAIN:
        return (void *)G_020010a0;

    case OS_ARENA_MAINEX:
        if (!OSi_MainExArenaEnabled)
            return NULL;
        if ((OS_GetConsoleType() & OS_CONSOLE_SIZE_MASK) == OS_CONSOLE_SIZE_4MB)
            return NULL;
        return (void *)G_023e0000;

    case OS_ARENA_ITCM:
        return (void *)G_01ff8280;

    case OS_ARENA_DTCM:
        return (void *)G_03000080;

    case OS_ARENA_SHARED:
        return (void *)HW_SHARED_ARENA_LO;

    case OS_ARENA_WRAM_MAIN:
        return (void *)HW_WRAM;

    default:
        return NULL;
    }
}
