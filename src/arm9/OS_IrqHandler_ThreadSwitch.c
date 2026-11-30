// decomp: module=itcm addr=0x01ff8058 name=OS_IrqHandler_ThreadSwitch
#include "include/nitro/cp/context.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Wakes every thread waiting in OS_WaitIrq (OSi_IrqThreadQueue), then, if a
// reschedule is pending, switches to the first ready thread in
// OSi_ThreadInfo (G_023c07e0), saving and restoring the divider/sqrt unit.

asm void OS_IrqHandler_ThreadSwitch(void)
{
    ldr     ip, =OSi_IrqThreadQueue
    mov     r3, #0
    ldr     ip, [ip]
    mov     r2, #1
    cmp     ip, #0
    beq     switch_thread
wake_next:
    str     r2, [ip, #0x64]
    str     r3, [ip, #0x78]
    str     r3, [ip, #0x7c]
    ldr     r0, [ip, #0x80]
    str     r3, [ip, #0x80]
    mov     ip, r0
    cmp     ip, #0
    bne     wake_next
    ldr     ip, =OSi_IrqThreadQueue
    str     r3, [ip]
    str     r3, [ip, #4]
    ldr     ip, =G_023c07e0
    mov     r1, #1
    strh    r1, [ip]
switch_thread:
    ldr     ip, =G_023c07e0
    ldrh    r1, [ip]
    cmp     r1, #0
    ldreq   pc, [sp], #4
    mov     r1, #0
    strh    r1, [ip]
    mov     r3, #0xd2
    msr     cpsr_c, r3
    add     r2, ip, #8
    ldr     r1, [r2]
find_ready:
    cmp     r1, #0
    ldrneh  r0, [r1, #0x64]
    cmpne   r0, #1
    ldrne   r1, [r1, #0x68]
    bne     find_ready
    cmp     r1, #0
    bne     have_thread
no_switch:
    mov     r3, #0x92
    msr     cpsr_c, r3
    ldr     pc, [sp], #4
have_thread:
    ldr     r0, [ip, #4]
    cmp     r1, r0
    beq     no_switch
    ldr     r3, [ip, #0xc]
    cmp     r3, #0
    beq     save_context
    stmdb   sp!, {r0, r1, ip}
    mov     lr, pc
    bx      r3
    ldmia   sp!, {r0, r1, ip}
save_context:
    str     r1, [ip, #4]
    mrs     r2, spsr
    str     r2, [r0, #0]!
    stmdb   sp!, {r0, r1}
    add     r0, r0, #0
    add     r0, r0, #0x48
    ldr     r1, =CP_SaveContext
    blx     r1
    ldmia   sp!, {r0, r1}
    ldmib   sp!, {r2, r3}
    stmib   r0!, {r2, r3}
    ldmib   sp!, {r2, r3, ip, lr}
    stmib   r0!, {r2-r14}^
    stmib   r0!, {lr}
    mov     r3, #0xd3
    msr     cpsr_c, r3
    stmib   r0!, {sp}
    stmdb   sp!, {r1}
    add     r0, r1, #0
    add     r0, r0, #0x48
    ldr     r1, =CPi_RestoreContext
    blx     r1
    ldmia   sp!, {r1}
    ldr     sp, [r1, #0x44]
    mov     r3, #0xd2
    msr     cpsr_c, r3
    ldr     r2, [r1, #0]!
    msr     spsr_fc, r2
    ldr     lr, [r1, #0x40]
    ldmib   r1, {r0-r14}^
    nop
    stmda   sp!, {r0-r3, ip, lr}
    ldmia   sp!, {pc}
}

