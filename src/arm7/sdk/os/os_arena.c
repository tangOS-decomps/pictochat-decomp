// flags: -O4,s -noThumb
#include "include/nitro/os/arena.h"
#include "include/os_arena.h"

// One-shot init guarded by the flag word at 0x03805164: brings up channels
// 1, 7 and 8 the first time it is called and does nothing afterwards.

extern int G_03805164;

void OS_InitArena(void)
{
    if (G_03805164 == 0) {
        G_03805164 = 1;
        OSi_InitArenaRange(1);
        OSi_InitArenaRange(7);
        OSi_InitArenaRange(8);
    }
}

//
// Caches the two per-id region answers into the shared-WRAM tables at
// 0x02fffdc4 and 0x02fffda0, so later queries can read them without
// recomputing.

void OSi_InitArenaRange(int id)
{
    ((void **)0x02fffdc4)[id] = OS_GetInitArenaHi(id);
    ((void **)0x02fffda0)[id] = OS_GetInitArenaLo(id);
}

void *OS_GetArenaHi(OSArenaId id)
{
    return OSi_ArenaInfo.hi[id];
}

void *OS_GetArenaLo(OSArenaId id)
{
    return OSi_ArenaInfo.lo[id];
}

void *OS_GetInitArenaHi(OSArenaId id)
{
    switch (id) {
    case OS_ARENA_MAIN_SUBPRIV:
        return (void *)HW_MAIN_MEM_SUBPRIV_END;
    case OS_ARENA_WRAM_SUB:
        return (void *)HW_PRV_WRAM;
    case OS_ARENA_WRAM_SUBPRIV: {
        // Up to the bottom of the system stack.
        u32 irqStackLo = HW_PRV_WRAM_IRQ_STACK_END - (u32)SDK_IRQ_STACKSIZE;
        u32 sysStackLo = HW_PRV_WRAM;

        if ((u32)G_03807258 > HW_PRV_WRAM) {
            sysStackLo = (u32)G_03807258;
        }
        if ((s32)SDK_SYS_STACKSIZE == 0) {
            return (void *)sysStackLo;
        }
        if ((s32)SDK_SYS_STACKSIZE < 0) {
            return (void *)(sysStackLo - (s32)SDK_SYS_STACKSIZE);
        }
        return (void *)(irqStackLo - (s32)SDK_SYS_STACKSIZE);
    }
    }
    return NULL;
}

//
// Region lookup by id. Id 1 answers with a fixed main-RAM symbol; ids 7 and 8
// answer with the low and high ends of the range between the ARM7 WRAM base
// 0x03800000 and the linker symbol G_03807258 (clamped so 7 never returns
// above the base and 8 never returns below it). Every other id gives NULL.
//
// The two `ldr rX,[pc,...]` of 0x03807258 are symbol relocations, not folded
// constants - that is why the comparisons against 0x03800000 survive -O4.

void *OS_GetInitArenaLo(OSArenaId id)
{
    switch (id) {
    case OS_ARENA_MAIN_SUBPRIV:
        return G_0231966c;
    case OS_ARENA_WRAM_SUB: {
        char *p = G_03807258;
        if (p > (char *)HW_PRV_WRAM)
            p = (char *)HW_PRV_WRAM;
        return p;
    }
    case OS_ARENA_WRAM_SUBPRIV: {
        char *p = (char *)HW_PRV_WRAM;
        if (G_03807258 > (char *)HW_PRV_WRAM)
            p = G_03807258;
        return p;
    }
    }
    return NULL;
}

void OS_SetArenaHi(OSArenaId id, void *p)
{
    OSi_ArenaInfo.hi[id] = p;
}

void OS_SetArenaLo(OSArenaId id, void *p)
{
    OSi_ArenaInfo.lo[id] = p;
}
