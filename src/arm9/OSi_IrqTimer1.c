#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqTimer1(void)
{
    OSi_IrqCallback(5);
}
