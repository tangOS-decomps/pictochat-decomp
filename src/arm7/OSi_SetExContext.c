// decomp: module=arm7 addr=0x022c6054 name=OSi_SetExContext
// flags: -noThumb
#include "include/nitro/os/context.h"

// HAND-ASM: fills the exception context block at 0x03805198 from the registers
// saved on the exception stack (ip) and the banked sp/lr of the faulting mode.

extern unsigned int G_03805198[];

asm void OSi_SetExContext(void)
{
        ldr     r1, =G_03805198
        str     r0, [r1, #0x50]
        ldr     r0, [ip]
        str     r0, [r1, #4]
        ldr     r0, [ip, #4]
        str     r0, [r1, #8]
        ldr     r0, [ip, #8]
        str     r0, [r1, #0xc]
        ldr     r0, [ip, #0xc]
        str     r0, [r1, #0x10]
        ldr     r2, [ip, #0x10]
        bic     r2, r2, #1
        add     r0, r1, #0x14
        stmia   r0, {r4-r11}
        mov     r0, #0
        str     r0, [r1, #0x48]
        ldr     r3, [r2]
        str     r3, [r1]
        ldr     r0, [r2, #4]
        str     r0, [r1, #0x34]
        ldr     r0, [r2, #8]
        str     r0, [r1, #0x40]
        mrs     r0, cpsr
        orr     r3, r3, #0x80
        bic     r3, r3, #0x20
        msr     cpsr_fsxc, r3
        str     sp, [r1, #0x38]
        str     lr, [r1, #0x3c]
        mrs     r2, spsr
        msr     cpsr_fsxc, r0
        bx      lr
}
