// decomp: module=unk_autoload_0 addr=0x02330700 name=OSi_IrqTimer2
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqTimer2(void)
{
    OSi_IrqCallback(6);
}
