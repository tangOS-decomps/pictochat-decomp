// decomp: module=unk_autoload_0 addr=0x02330a90 name=OSi_FreeCardBus
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

#define EXMEMCNT_CARD_ARM7 0x0800

void OSi_FreeCardBus(void)
{
    reg_MI_EXMEMCNT |= EXMEMCNT_CARD_ARM7;
}
