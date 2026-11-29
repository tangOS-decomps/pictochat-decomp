// decomp: module=unk_autoload_0 addr=0x0233070c name=OSi_IrqTimer3
#include "include/os_irq.h"

void OSi_IrqCallback(int index);

void OSi_IrqTimer3(void)
{
    OSi_IrqCallback(7);
}
