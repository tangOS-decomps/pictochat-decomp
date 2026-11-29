// decomp: module=unk_autoload_0 addr=0x023306dc name=OSi_IrqDma3
#include "include/os_irq.h"

void OSi_IrqCallback(int index);

void OSi_IrqDma3(void)
{
    OSi_IrqCallback(3);
}
