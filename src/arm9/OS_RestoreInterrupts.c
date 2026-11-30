// decomp: module=unk_autoload_0 addr=0x02332094 name=OS_RestoreInterrupts
#include "include/nds/types.h"
#include "include/nitro/os/interrupt.h"
// Puts back an IRQ mask state returned by OS_DisableInterrupts.
asm u32 OS_RestoreInterrupts(u32 state)
{
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}
