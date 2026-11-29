// decomp: module=arm7 addr=0x022c5530 name=OSi_IdleThreadProc
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Idle thread body: enables interrupts and halts forever.

extern void FUN_022c5540(void);  /* veneer to SVC_Halt */

void OSi_IdleThreadProc(void *arg)
{
    (void)OS_EnableInterrupts();
    while (1)
        FUN_022c5540();
}
