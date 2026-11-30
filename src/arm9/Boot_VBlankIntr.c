// decomp: module=unk_autoload_0 addr=0x02320190 name=Boot_VBlankIntr
#include "include/os_irq.h"

/* Tells OS_WaitIrq the V-blank interrupt happened. */
void Boot_VBlankIntr(void)
{
    OS_IRQ_CHECK_FLAG |= 1;
}
