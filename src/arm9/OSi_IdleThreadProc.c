// decomp: module=unk_autoload_0 addr=0x02331080 name=OSi_IdleThreadProc
#include "include/game_common.h"

u32 OS_EnableInterrupts(void);
void OS_Halt(void);

// Body of the idle thread: sleep until the next interrupt, forever.
void OSi_IdleThreadProc(void *arg)
{
    OS_EnableInterrupts();
    while (TRUE)
        OS_Halt();
}
