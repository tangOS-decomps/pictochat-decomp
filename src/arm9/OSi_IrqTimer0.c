#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqTimer0(void)
{
    OSi_IrqCallback(4);
}
