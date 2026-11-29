// decomp: module=unk_autoload_0 addr=0x02331534 name=OSi_WaitVCount0
// Spins with interrupts off (IME = 0) until the display reaches line 0.
#include "include/nitro/os/valarm.h"

asm void OSi_WaitVCount0(void)
{
    mov r12, #0x04000000
    ldr r1, [r12, #0x208]       // REG_IME
    str r12, [r12, #0x208]      // low bit clear: IME off
wait:
    ldrh r0, [r12, #6]          // REG_VCOUNT
    cmp r0, #0
    bne wait
    str r1, [r12, #0x208]
    bx lr
}
