#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OSi_IrqDma2(void)
{
    OSi_IrqCallback(2);
}
