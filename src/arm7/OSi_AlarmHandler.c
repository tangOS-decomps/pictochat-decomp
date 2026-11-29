// decomp: module=arm7 addr=0x022c6688 name=OSi_AlarmHandler
// flags: -noThumb
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"

// HAND-ASM: timer 1 interrupt entry for the alarm system.

asm void OSi_AlarmHandler(void *arg)
{
        stmfd   sp!, {r0, lr}
        bl      OSi_ArrangeTimer
        ldmfd   sp!, {r0, lr}
        bx      lr
}
