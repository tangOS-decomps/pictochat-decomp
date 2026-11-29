// decomp: module=unk_autoload_0 addr=0x0233070c name=OSi_IrqTimer3
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqTimer3(void)
{
    OSi_IrqCallback(7);
}
