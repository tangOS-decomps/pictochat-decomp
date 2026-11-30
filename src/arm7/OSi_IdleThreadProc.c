// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"
#include "include/os_wram_arm7.h"

// Idle thread body: enables interrupts and halts forever.

void OSi_IdleThreadProc(void *arg)
{
    (void)OS_EnableInterrupts();
    while (1)
        FUN_022c5540();
}
