#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

void OS_InitIrqTable(void)
{
    OSi_IrqThreadQueue.head = OSi_IrqThreadQueue.tail = NULL;
}

