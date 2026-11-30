// flags: -O4,p
#include "include/os_arena.h"
#include "include/nitro/os/arena.h"
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"
#include "include/nitro/os/system.h"

// Sets every arena to its link-time bounds; the extended main RAM arena
// starts empty (OS_InitArenaEx opens it).
void OS_InitArena(void)
{
    if (OSi_ArenaInitialized)
        return;
    OSi_ArenaInitialized = 1;

    OS_SetArenaHi(OS_ARENA_MAIN, OS_GetInitArenaHi(OS_ARENA_MAIN));
    OS_SetArenaLo(OS_ARENA_MAIN, OS_GetInitArenaLo(OS_ARENA_MAIN));

    OS_SetArenaLo(OS_ARENA_MAINEX, NULL);
    OS_SetArenaHi(OS_ARENA_MAINEX, NULL);

    OS_SetArenaHi(OS_ARENA_ITCM, OS_GetInitArenaHi(OS_ARENA_ITCM));
    OS_SetArenaLo(OS_ARENA_ITCM, OS_GetInitArenaLo(OS_ARENA_ITCM));

    OS_SetArenaHi(OS_ARENA_DTCM, OS_GetInitArenaHi(OS_ARENA_DTCM));
    OS_SetArenaLo(OS_ARENA_DTCM, OS_GetInitArenaLo(OS_ARENA_DTCM));

    OS_SetArenaHi(OS_ARENA_SHARED, OS_GetInitArenaHi(OS_ARENA_SHARED));
    OS_SetArenaLo(OS_ARENA_SHARED, OS_GetInitArenaLo(OS_ARENA_SHARED));

    OS_SetArenaHi(OS_ARENA_WRAM_MAIN, OS_GetInitArenaHi(OS_ARENA_WRAM_MAIN));
    OS_SetArenaLo(OS_ARENA_WRAM_MAIN, OS_GetInitArenaLo(OS_ARENA_WRAM_MAIN));
}

#define HW_MAIN_MEM 0x02000000
#define HW_C6_PR_4MB 0x2a

// Opens the extended main RAM arena (empty on a 4MB console) and sets MPU
// region 1 over main RAM.
void OS_InitArenaEx(void)
{
    (void)OS_GetConsoleType();

    OS_SetArenaHi(OS_ARENA_MAINEX, OS_GetInitArenaHi(OS_ARENA_MAINEX));
    OS_SetArenaLo(OS_ARENA_MAINEX, OS_GetInitArenaLo(OS_ARENA_MAINEX));

    OS_SetProtectionRegionEx(1, HW_MAIN_MEM, HW_C6_PR_4MB);
}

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

void OS_SetArenaHi(OSArenaId id, void *newHi)
{
    OSi_ArenaInfo.hi[id] = newHi;
}

void OS_SetArenaLo(OSArenaId id, void *newLo)
{
    OSi_ArenaInfo.lo[id] = newLo;
}
