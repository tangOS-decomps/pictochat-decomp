// decomp: module=unk_autoload_0 addr=0x023320ac name=OS_DisableInterrupts_IrqAndFiq
#include "include/nds/types.h"
#include "include/nitro/os/interrupt.h"
// Masks both IRQ and FIQ and returns their previous state.
asm u32 OS_DisableInterrupts_IrqAndFiq(void)
{
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
}
