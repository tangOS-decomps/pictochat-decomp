// decomp: module=unk_autoload_0 addr=0x023320c0 name=OS_RestoreInterrupts_IrqAndFiq
#include "include/nds/types.h"
#include "include/nitro/os/interrupt.h"
// Puts back an IRQ/FIQ mask state.
asm u32 OS_RestoreInterrupts_IrqAndFiq(u32 state)
{
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
}
