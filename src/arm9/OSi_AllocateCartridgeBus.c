// decomp: module=unk_autoload_0 addr=0x02330a34 name=OSi_AllocateCartridgeBus
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

#define EXMEMCNT_CARTRIDGE_ARM7 0x0080

void OSi_AllocateCartridgeBus(void)
{
    reg_MI_EXMEMCNT = (u16)(reg_MI_EXMEMCNT & ~EXMEMCNT_CARTRIDGE_ARM7);
}
