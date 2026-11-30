// flags: -O4,p -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/os_wram_arm7.h"
#include "include/nitro/os/thread.h"

// HAND-ASM PRIMITIVE: ARM7 IRQ dispatcher. Returns at once when REG_IME is
// off or nothing enabled is pending; otherwise acknowledges the lowest
// pending bit in IF and jumps to its OS_IRQTable entry (G_038048e0) with
// OS_IrqHandler_ThreadSwitch as the return address. That return address is
// the WRAM run address 0x037fbf20, hence the FUN_ name.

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
        ldr     r1, =OS_IRQTable
        ldr     r0, [r1, r0, lsl #2]
        ldr     lr, =FUN_037fbf20
        bx      r0
}

// HAND-ASM PRIMITIVE: runs after every IRQ handler. Wakes every thread in
// the IRQ wait queue (G_03804eec), and when a reschedule is pending picks
// the first ready thread from the thread list (OSi_ThreadInfo, G_03804f84),
// calls the switch callback, saves the interrupted thread's registers and
// restores the new one's, so the IRQ return lands in the new thread.

asm void OS_IrqHandler_ThreadSwitch(void)
{
        ldr     ip, =OSi_IrqThreadQueue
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
        ldr     ip, =OSi_IrqThreadQueue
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
