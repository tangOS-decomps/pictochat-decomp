#include "include/game_common.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

// Body of the idle thread: sleep until the next interrupt, forever.
void OSi_IdleThreadProc(void *arg)
{
    OS_EnableInterrupts();
    while (TRUE)
        OS_Halt();
}
