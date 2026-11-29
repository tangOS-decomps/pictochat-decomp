// decomp: module=unk_autoload_0 addr=0x023306e8 name=OSi_IrqTimer0
#include "include/os_irq.h"

void OSi_IrqCallback(int index);

void OSi_IrqTimer0(void)
{
    OSi_IrqCallback(4);
}
