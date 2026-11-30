// decomp: module=unk_autoload_0 addr=0x02330a7c name=OSi_AllocateCardBus
#include "include/os_spinlock.h"
#include "include/nitro/os/spinlock.h"

#define EXMEMCNT_CARD_ARM7 0x0800

void OSi_AllocateCardBus(void)
{
    reg_MI_EXMEMCNT &= ~EXMEMCNT_CARD_ARM7;
}
