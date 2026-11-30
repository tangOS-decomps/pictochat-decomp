// decomp: module=unk_autoload_0 addr=0x023307d4 name=OS_EnableIrqMask
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

OSIrqMask OS_EnableIrqMask(OSIrqMask intr)
{
    u16 ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = prep | intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}
