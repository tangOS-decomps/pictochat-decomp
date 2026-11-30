// decomp: module=unk_autoload_0 addr=0x023306dc name=OSi_IrqDma3
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqDma3(void)
{
    OSi_IrqCallback(3);
}
