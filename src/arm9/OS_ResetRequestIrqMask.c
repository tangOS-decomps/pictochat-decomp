// decomp: module=unk_autoload_0 addr=0x0233081c name=OS_ResetRequestIrqMask
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr)
{
    u16 ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IF;
    reg_OS_IF = intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}
