// decomp: module=unk_autoload_0 addr=0x02331678 name=OS_GetInitArenaHi
#include "include/os_arena.h"
#include "include/nitro/os/arena.h"
#include "include/nitro/os/system.h"

void *OS_GetInitArenaHi(OSArenaId id)
{
    switch (id) {
    case OS_ARENA_MAIN:
        return (void *)HW_MAIN_MEM_MAIN_END;

    case OS_ARENA_MAINEX:
        if (!OSi_MainExArenaEnabled)
            return NULL;
        if ((OS_GetConsoleType() & OS_CONSOLE_SIZE_MASK) == OS_CONSOLE_SIZE_4MB)
            return NULL;
        return (void *)HW_MAIN_MEM_EX_END;

    case OS_ARENA_ITCM:
        return (void *)HW_ITCM_END;

    case OS_ARENA_DTCM: {
        u32 irqStackLo = (u32)G_03000000 + 0x3f80 - (s32)G_00001000;
        u32 sysStackLo;

        if ((s32)G_00000000 == 0) {
            // No fixed system stack size: it takes everything from the
            // DTCM arena start up to the IRQ stack.
            sysStackLo = (u32)G_03000000;
            if (sysStackLo < (u32)G_03000080)
                sysStackLo = (u32)G_03000080;
        } else if ((s32)G_00000000 < 0) {
            sysStackLo = (u32)G_03000080 - (s32)G_00000000;
        } else {
            sysStackLo = irqStackLo - (s32)G_00000000;
        }
        return (void *)sysStackLo;
    }

    case OS_ARENA_SHARED:
        return (void *)HW_SHARED_ARENA_HI;

    case OS_ARENA_WRAM_MAIN:
        return (void *)HW_WRAM;

    default:
        return NULL;
    }
}
