// decomp: module=arm7 addr=0x022c60d4 name=OSi_DisplayExContext
// flags: -noThumb
#include "include/nitro/os/context.h"

// HAND-ASM: if a user exception handler is set, calls it in system mode with the
// context block and the user argument.

extern unsigned int G_0380518c[];
extern unsigned int D_0380518c[];
extern unsigned int G_03805190[];
extern unsigned int G_03805198[];
extern void L_037fdbb0(void);  /* WRAM address of the ldmfd right after bx ip */

asm void OSi_DisplayExContext(void)
{
        stmfd   sp!, {r3, lr}
        ldr     r0, =G_0380518c
        ldr     r0, [r0]
        cmp     r0, #0
        beq     @done
        mrs     r2, cpsr
        mov     r0, sp
        ldr     r1, =0x9f
        msr     cpsr_fsxc, r1
        mov     r1, sp
        mov     sp, r0
        stmfd   sp!, {r1, r2}
        ldr     r0, =G_03805198
        ldr     r1, =G_03805190
        ldr     r1, [r1]
        ldr     ip, =D_0380518c
        ldr     ip, [ip]
        ldr     lr, =L_037fdbb0
        bx      ip
        ldmfd   sp!, {r1, r2}
        mov     sp, r1
        msr     cpsr_fsxc, r2
@done:
        ldmfd   sp!, {r3, lr}
        bx      lr
}
