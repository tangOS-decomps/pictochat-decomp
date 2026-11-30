#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqDma1(void)
{
    OSi_IrqCallback(1);
}
