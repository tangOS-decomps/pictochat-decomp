// decomp: module=unk_autoload_0 addr=0x023306c4 name=OSi_IrqDma1
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqDma1(void)
{
    OSi_IrqCallback(1);
}
