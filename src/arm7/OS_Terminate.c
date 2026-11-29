// decomp: module=arm7 addr=0x022c6e94 name=OS_Terminate
// flags: -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"

// Fatal-error entry: runs the one-time notify at 0x022c6ed0 the first time the
// flag at 0x03805224 is clear, reports through OS_DisableInterrupts either way, then
// spins forever pumping FUN_022c5540.

extern void FUN_022c6ed0(int code);
extern void FUN_022c5540(void);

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
