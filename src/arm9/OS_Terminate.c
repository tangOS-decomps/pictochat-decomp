#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"

// Runs OS_DisableInterrupts once and then halts the CPU forever - this never
// returns, which is why there is no epilogue after the loop.

#pragma thumb on
void OS_Terminate(void)
{
    OS_DisableInterrupts();
    for (;;) OS_Halt();
}
