#include "include/nds/types.h"
#include "include/nitro/os/interrupt.h"
// Sets the IRQ mask bit in CPSR and returns its previous state.
asm u32 OS_DisableInterrupts(void)
{
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}
