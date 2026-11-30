#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

#define EXMEMCNT_CARTRIDGE_ARM7 0x0080

void OSi_FreeCartridgeBus(void)
{
    reg_MI_EXMEMCNT |= EXMEMCNT_CARTRIDGE_ARM7;
}
