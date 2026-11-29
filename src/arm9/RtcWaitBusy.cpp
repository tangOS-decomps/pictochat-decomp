//cpp
// decomp: module=unk_autoload_0 addr=0x02339e54 name=RtcWaitBusy
// flags: -noThumb
// Spins until the pending RTC request has finished. Hand-written ARM in the
// SDK (a plain loop on rtcWork.lock).

#include "include/rtc.h"

extern "C" asm void RtcWaitBusy(void)
{
    ldr r12, =G_023c35a0 + 4
loop:
    ldr r0, [r12]
    cmp r0, #RTC_LOCK_ON
    beq loop
    bx lr
}
