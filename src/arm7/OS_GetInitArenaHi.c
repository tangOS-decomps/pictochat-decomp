// decomp: module=arm7 addr=0x022c5ab4 name=OS_GetInitArenaHi
// flags: -O4,s -noThumb
#include "include/nitro/os/arena.h"

/* Linker-defined stack sizes (their addresses are the values). */
extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];
extern char G_03807258[];   /* end of the ARM7 private WRAM image */

#define HW_PRV_WRAM             0x03800000
#define HW_PRV_WRAM_IRQ_STACK_END 0x0380ff80

void *OS_GetInitArenaHi(int id)
{
    switch (id) {
    case 1:     /* main memory, ARM7 private */
        return (void *)0x027ff000;
    case 7:     /* shared WRAM given to the ARM7 */
        return (void *)HW_PRV_WRAM;
    case 8: {   /* ARM7 private WRAM: up to the bottom of the system stack */
        unsigned int irqStackLo = HW_PRV_WRAM_IRQ_STACK_END - (unsigned int)SDK_IRQ_STACKSIZE;
        unsigned int sysStackLo = HW_PRV_WRAM;

        if ((unsigned int)G_03807258 > HW_PRV_WRAM) {
            sysStackLo = (unsigned int)G_03807258;
        }
        if ((int)SDK_SYS_STACKSIZE == 0) {
            return (void *)sysStackLo;
        }
        if ((int)SDK_SYS_STACKSIZE < 0) {
            return (void *)(sysStackLo - (int)SDK_SYS_STACKSIZE);
        }
        return (void *)(irqStackLo - (int)SDK_SYS_STACKSIZE);
    }
    }
    return 0;
}
