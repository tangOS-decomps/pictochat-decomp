// flags: -O4,p -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/os_wram_arm7.h"

// Fatal-error entry: the first time (flag at 0x03805224 clear) it runs the
// one-time notify FUN_022cc6bc through its veneer FUN_022c6ed0; either way it
// disables interrupts and then halts forever (SVC_Halt, veneer FUN_022c5540).

extern int G_03805224;

void OS_Terminate(void)
{
    if (G_03805224 == 0) {
        G_03805224 = 1;
        FUN_022c6ed0(0);
        OS_DisableInterrupts();
    } else {
        OS_DisableInterrupts();
    }

    for (;;) {
        FUN_022c5540();
    }
}

// Parks the ARM7 for good. The power manager jumps here after cutting power.

void OS_HaltForever(void)
{
    while (1)
        FUN_022c5540();
}
