#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/systemCall.h"

// Sleeps until the next V-blank interrupt has been handled.
void OS_WaitVBlankIntr(void)
{
    SVC_WaitByLoop(1);
    OS_WaitIrq(1, OS_IE_V_BLANK);
}
