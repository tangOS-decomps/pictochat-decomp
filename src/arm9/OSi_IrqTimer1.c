// decomp: module=unk_autoload_0 addr=0x023306f4 name=OSi_IrqTimer1
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqTimer1(void)
{
    OSi_IrqCallback(5);
}
