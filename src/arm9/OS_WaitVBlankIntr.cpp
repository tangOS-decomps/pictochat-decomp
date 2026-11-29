//cpp
// decomp: module=unk_autoload_0 addr=0x0233210c name=OS_WaitVBlankIntr
#include "include/os_irq.h"

#define OS_IE_V_BLANK 1

extern "C" void SVC_WaitByLoop(int count);

// Sleeps until the next V-blank interrupt has been handled.
extern "C" void OS_WaitVBlankIntr(void)
{
    SVC_WaitByLoop(1);
    OS_WaitIrq(1, OS_IE_V_BLANK);
}
