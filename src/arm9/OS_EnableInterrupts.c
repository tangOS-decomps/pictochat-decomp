// decomp: module=unk_autoload_0 addr=0x0233206c name=OS_EnableInterrupts
#include "include/nds/types.h"
#include "include/nitro/os/interrupt.h"
// Clears the IRQ mask bit in CPSR and returns its previous state.
asm u32 OS_EnableInterrupts(void)
{
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}
