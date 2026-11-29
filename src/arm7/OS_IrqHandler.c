// decomp: module=arm7 addr=0x022c443c name=OS_IrqHandler
// flags: -noThumb
#include "include/nitro/os/interrupt.h"

// HAND-ASM PRIMITIVE: ARM7 IRQ dispatcher. Returns at once when REG_IME is
// off or nothing enabled is pending; otherwise acknowledges the lowest
// pending bit in IF and jumps to its OS_IRQTable entry (G_038048e0) with
// OS_IrqHandler_ThreadSwitch as the return address. That return address is
// the WRAM run address 0x037fbf20, hence the FUN_ name.

extern void *G_038048e0[];
extern void FUN_037fbf20(void);

asm void OS_IrqHandler(void)
{
        stmdb   sp!, {lr}
        mov     ip, #0x4000000
        add     ip, ip, #0x210
        ldr     r1, [ip, #-8]
        cmp     r1, #0
        ldmeqia sp!, {pc}
        ldmia   ip, {r1, r2}
        ands    r1, r1, r2
        ldmeqia sp!, {pc}
        mov     r3, #1
        mov     r0, #0
@loop:
        ands    r2, r1, r3, lsl r0
        addeq   r0, r0, #1
        beq     @loop
        str     r2, [ip, #4]
        ldr     r1, =G_038048e0
        ldr     r0, [r1, r0, lsl #2]
        ldr     lr, =FUN_037fbf20
        bx      r0
}
