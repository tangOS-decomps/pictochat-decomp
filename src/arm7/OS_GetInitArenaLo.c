// decomp: module=arm7 addr=0x022c5b30 name=OS_GetInitArenaLo
// flags: -O4,s -noThumb
//
// Region lookup by id. Id 1 answers with a fixed main-RAM symbol; ids 7 and 8
// answer with the low and high ends of the range between the ARM7 WRAM base
// 0x03800000 and the linker symbol G_03807258 (clamped so 7 never returns
// above the base and 8 never returns below it). Every other id gives NULL.
//
// The two `ldr rX,[pc,...]` of 0x03807258 are symbol relocations, not folded
// constants - that is why the comparisons against 0x03800000 survive -O4.
#include "include/nitro/os/arena.h"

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
