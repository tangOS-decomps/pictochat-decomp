// decomp: module=itcm addr=0x01ff8000 name=OS_IrqHandler
// Lowest pending-and-enabled IRQ wins: acknowledge it in IF, then tail-call its
// OS_IRQTable entry with OS_IrqHandler_ThreadSwitch as the return address.
extern void *OS_IRQTable[];
extern void OS_IrqHandler_ThreadSwitch(void);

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
    mov     r3, #0x80000000
loop:
    clz     r0, r1
    bics    r1, r1, r3, lsr r0
    bne     loop
    mov     r1, r3, lsr r0
    str     r1, [ip, #4]
    rsbs    r0, r0, #0x1f
    ldr     r1, =OS_IRQTable
    ldr     r0, [r1, r0, lsl #2]
    ldr     lr, =OS_IrqHandler_ThreadSwitch
    bx      r0
}
