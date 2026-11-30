// decomp: module=arm7 addr=0x022c5ab4 name=OS_GetInitArenaHi
// flags: -O4,s -noThumb
#include "include/nitro/os/arena.h"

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
