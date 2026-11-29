// decomp: module=unk_autoload_0 addr=0x023307b4 name=OS_SetIrqMask
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

OSIrqMask OS_SetIrqMask(OSIrqMask intr)
{
    u16 ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}
