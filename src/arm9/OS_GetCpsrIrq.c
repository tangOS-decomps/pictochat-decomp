// decomp: module=unk_autoload_0 addr=0x023320d8 name=OS_GetCpsrIrq
// Hand-written asm, like OS_DisableInterrupts / OS_RestoreInterrupts and the
// processor-mode functions next to it in the ROM: returns the CPSR's IRQ-disable
// bit (0x80), the bit those functions toggle. A bare register read, so there is
// no C form to lose.
#include "include/nitro/os/interrupt.h"

asm unsigned int OS_GetCpsrIrq(void) { mrs r0, cpsr; and r0, r0, #0x80; bx lr }

