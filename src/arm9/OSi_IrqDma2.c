// decomp: module=unk_autoload_0 addr=0x023306d0 name=OSi_IrqDma2
#include "include/os_irq.h"

void OSi_IrqCallback(int index);

void OSi_IrqDma2(void)
{
    OSi_IrqCallback(2);
}
