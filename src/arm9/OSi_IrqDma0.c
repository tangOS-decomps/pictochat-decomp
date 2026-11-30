// decomp: module=unk_autoload_0 addr=0x023306b8 name=OSi_IrqDma0
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqDma0(void)
{
    OSi_IrqCallback(0);
}
