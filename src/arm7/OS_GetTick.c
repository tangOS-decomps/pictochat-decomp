// decomp: module=arm7 addr=0x022c625c name=OS_GetTick
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// The tick is the 48-bit timer-0 overflow count (OSi_TickCounter) above the
// live 16-bit timer value.

OSTick OS_GetTick(void)
{
    int enabled = OS_DisableInterrupts();
    volatile u16 countL;
    volatile OSTick countH;

    countL = reg_OS_TM0CNT_L;
    countH = OSi_TickCounter & 0xffffffffffffULL;

    /* An overflow that is raised but not yet serviced still counts. */
    if ((reg_OS_IF & OS_IE_TIMER0) && !(countL & 0x8000)) {
        countH++;
    }
    OS_RestoreInterrupts(enabled);
    return (countH << 16) | countL;
}
