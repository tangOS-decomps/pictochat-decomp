// decomp: module=unk_autoload_0 addr=0x02331ca8 name=OS_GetTick
#include "include/os_tick.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// Ticks since OS_InitTick: the overflow count in the high 48 bits and the
// live timer 0 count in the low 16.
OSTick OS_GetTick(void)
{
    vu16 countL;
    vu64 countH;
    u32 enabled = OS_DisableInterrupts();

    *(u16 *)&countL = reg_OS_TM0CNT_L;
    countH = OSi_TickCounter & 0x0000ffffffffffffULL;

    // The timer wrapped but its interrupt has not run yet.
    if ((reg_OS_IF & OS_IE_TIMER0) && !(countL & 0x8000))
        countH++;

    (void)OS_RestoreInterrupts(enabled);
    return (countH << 16) | countL;
}
