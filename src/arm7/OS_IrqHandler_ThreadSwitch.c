// decomp: module=arm7 addr=0x022c4490 name=OS_IrqHandler_ThreadSwitch
// flags: -noThumb
#include "include/nitro/os/interrupt.h"

// HAND-ASM PRIMITIVE: runs after every IRQ handler. Wakes every thread in
// the IRQ wait queue (G_03804eec), and when a reschedule is pending picks
// the first ready thread from the thread list (OSi_ThreadInfo, G_03804f84),
// calls the switch callback, saves the interrupted thread's registers and
// restores the new one's, so the IRQ return lands in the new thread.

extern unsigned int G_03804eec[];
extern unsigned short G_03804f84[];

asm void OS_IrqHandler_ThreadSwitch(void)
{
        ldr     ip, =G_03804eec
        mov     r3, #0
        ldr     ip, [ip]
        mov     r2, #1
        cmp     ip, #0
        beq     @wokenAll
@wakeLoop:
        str     r2, [ip, #0x48]
        str     r3, [ip, #0x5c]
        str     r3, [ip, #0x60]
        ldr     r0, [ip, #0x64]
        str     r3, [ip, #0x64]
        mov     ip, r0
        cmp     ip, #0
        bne     @wakeLoop
        ldr     ip, =G_03804eec
        str     r3, [ip]
        str     r3, [ip, #4]
        ldr     ip, =G_03804f84
        mov     r1, #1
        strh    r1, [ip]
@wokenAll:
        ldr     ip, =G_03804f84
        ldrh    r1, [ip]
        cmp     r1, #0
        ldreq   pc, [sp], #4
        mov     r1, #0
        strh    r1, [ip]
        mov     r3, #0xd2
        msr     cpsr_c, r3
        add     r2, ip, #8
        ldr     r1, [r2]
@findReady:
        cmp     r1, #0
        ldrneh  r0, [r1, #0x48]
        cmpne   r0, #1
        ldrne   r1, [r1, #0x4c]
        bne     @findReady
        cmp     r1, #0
        bne     @found
@noSwitch:
        mov     r3, #0x92
        msr     cpsr_c, r3
        ldr     pc, [sp], #4
@found:
        ldr     r0, [ip, #4]
        cmp     r1, r0
        beq     @noSwitch
        ldr     r3, [ip, #0xc]
        cmp     r3, #0
        beq     @noCallback
        stmdb   sp!, {r0, r1, ip}
        mov     lr, pc
        bx      r3
        ldmia   sp!, {r0, r1, ip}
@noCallback:
        str     r1, [ip, #4]
        mrs     r2, spsr
        str     r2, [r0, #0]!
        ldmib   sp!, {r2, r3}
        stmib   r0!, {r2, r3}
        ldmib   sp!, {r2, r3, ip, lr}
        stmib   r0!, {r2-r14}^
        stmib   r0!, {lr}
        mov     r3, #0xd3
        msr     cpsr_c, r3
        stmib   r0!, {sp}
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
